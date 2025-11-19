/*
 * ============================================================================
 * Monitor Thread Module for CASH-X Shell
 * ============================================================================
 * Monitors background jobs and updates their status automatically
 * 
 * This thread periodically checks job states and cleans up completed jobs
 * ============================================================================
 */

#include "cashx.h"

/* Monitor thread main function */
void *monitor_thread_main(void *arg) {
    (void)arg;  /* Unused */
    
    while (g_shell.running) {
        /* Check for completed background jobs */
        pid_t pid;
        int status;
        
        while ((pid = waitpid(-1, &status, WNOHANG)) > 0) {
            /* Find job by PID and update status */
            JobRecord *job = jobs_find_by_pid(pid);
            
            if (job) {
                if (WIFEXITED(status)) {
                    jobs_update_status(pid, JOB_COMPLETED);
                    
                    char log_msg[MAX_INPUT_SIZE];
                    snprintf(log_msg, sizeof(log_msg), 
                             "Job [%d] completed (exit code: %d)", 
                             job->job_id, WEXITSTATUS(status));
                    logger_enqueue(log_msg, 0);
                    
                } else if (WIFSIGNALED(status)) {
                    jobs_update_status(pid, JOB_TERMINATED);
                    
                    char log_msg[MAX_INPUT_SIZE];
                    snprintf(log_msg, sizeof(log_msg), 
                             "Job [%d] terminated by signal %d", 
                             job->job_id, WTERMSIG(status));
                    logger_enqueue(log_msg, 1);
                }
            }
        }
        
        /* Periodically cleanup completed jobs */
        jobs_cleanup_completed();
        
        /* Sleep for a short interval */
        usleep(500000);  /* 500ms */
    }
    
    return NULL;
}

/* Start the monitor thread */
void monitor_start(void) {
    if (pthread_create(&g_shell.monitor_thread, NULL, monitor_thread_main, NULL) != 0) {
        error_print("Failed to create monitor thread");
    }
}

/* Stop the monitor thread */
void monitor_stop(void) {
    /* Signal thread to stop by setting running flag to 0 */
    g_shell.running = 0;
    
    /* Wait for thread to finish */
    pthread_join(g_shell.monitor_thread, NULL);
}
