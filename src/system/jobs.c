/*
 * ============================================================================
 * Job Control Module for CASH-X Shell
 * ============================================================================
 * Manages background jobs with thread-safe operations
 * ============================================================================
 */

#include "cashx.h"

/* Add a new job to the job table */
int jobs_add(pid_t pid, const char *command, int background) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    if (g_shell.job_table.active_count >= MAX_JOBS) {
        error_print("Maximum job limit reached");
        pthread_mutex_unlock(&g_shell.job_table.lock);
        return -1;
    }
    
    /* Find free slot */
    int slot = -1;
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id == 0) {
            slot = i;
            break;
        }
    }
    
    if (slot < 0) {
        pthread_mutex_unlock(&g_shell.job_table.lock);
        return -1;
    }
    
    /* Assign job ID (1-indexed for user display) */
    int job_id = slot + 1;
    
    /* Initialize job record */
    g_shell.job_table.jobs[slot].job_id = job_id;
    g_shell.job_table.jobs[slot].process_id = pid;
    strncpy(g_shell.job_table.jobs[slot].command, command, MAX_INPUT_SIZE - 1);
    g_shell.job_table.jobs[slot].command[MAX_INPUT_SIZE - 1] = '\0';
    g_shell.job_table.jobs[slot].status = JOB_RUNNING;
    g_shell.job_table.jobs[slot].start_time = time(NULL);
    
    g_shell.job_table.active_count++;
    
    if (background) {
        printf("[%d] %d\n", job_id, pid);
    }
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
    return job_id;
}

/* Remove a job from the table */
int jobs_remove(int job_id) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    int slot = job_id - 1;
    if (slot < 0 || slot >= MAX_JOBS || g_shell.job_table.jobs[slot].job_id == 0) {
        pthread_mutex_unlock(&g_shell.job_table.lock);
        return -1;
    }
    
    /* Clear job record */
    memset(&g_shell.job_table.jobs[slot], 0, sizeof(JobRecord));
    g_shell.job_table.active_count--;
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
    return 0;
}

/* Update job status by PID */
int jobs_update_status(pid_t pid, JobStatus status) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id != 0 && 
            g_shell.job_table.jobs[i].process_id == pid) {
            g_shell.job_table.jobs[i].status = status;
            pthread_mutex_unlock(&g_shell.job_table.lock);
            return 0;
        }
    }
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
    return -1;
}

/* Find job by ID */
JobRecord *jobs_find_by_id(int job_id) {
    int slot = job_id - 1;
    if (slot < 0 || slot >= MAX_JOBS || g_shell.job_table.jobs[slot].job_id == 0) {
        return NULL;
    }
    return &g_shell.job_table.jobs[slot];
}

/* Find job by PID */
JobRecord *jobs_find_by_pid(pid_t pid) {
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id != 0 && 
            g_shell.job_table.jobs[i].process_id == pid) {
            return &g_shell.job_table.jobs[i];
        }
    }
    return NULL;
}

/* List all active jobs */
void jobs_list_all(void) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    int count = 0;
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id != 0) {
            JobRecord *job = &g_shell.job_table.jobs[i];
            
            char *status_str;
            switch (job->status) {
                case JOB_RUNNING: status_str = "Running"; break;
                case JOB_STOPPED: status_str = "Stopped"; break;
                case JOB_COMPLETED: status_str = "Done"; break;
                case JOB_TERMINATED: status_str = "Terminated"; break;
                default: status_str = "Unknown"; break;
            }
            
            printf("[%d] %-10s PID: %-6d %s\n", 
                   job->job_id, status_str, job->process_id, job->command);
            count++;
        }
    }
    
    if (count == 0) {
        printf("No active jobs\n");
    }
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
}

/* Clean up completed jobs */
void jobs_cleanup_completed(void) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id != 0 && 
            (g_shell.job_table.jobs[i].status == JOB_COMPLETED || 
             g_shell.job_table.jobs[i].status == JOB_TERMINATED)) {
            
            printf("[%d] Done: %s\n", 
                   g_shell.job_table.jobs[i].job_id, 
                   g_shell.job_table.jobs[i].command);
            
            memset(&g_shell.job_table.jobs[i], 0, sizeof(JobRecord));
            g_shell.job_table.active_count--;
        }
    }
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
}
