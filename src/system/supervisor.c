/*
 * ============================================================================
 * Supervisor Module for CASH-X Shell
 * ============================================================================
 * Manages cleanup of background processes and resources on shell exit
 * ============================================================================
 */

#include "cashx.h"

/* Initialize supervisor */
void supervisor_initialize(void) {
    /* Initialize job table lock */
    pthread_mutex_init(&g_shell.job_table.lock, NULL);
    g_shell.job_table.active_count = 0;
    
    /* Clear all job slots */
    memset(g_shell.job_table.jobs, 0, sizeof(g_shell.job_table.jobs));
}

/* Terminate all running background jobs */
void supervisor_terminate_all_jobs(void) {
    pthread_mutex_lock(&g_shell.job_table.lock);
    
    info_print("Terminating all background jobs...");
    
    for (int i = 0; i < MAX_JOBS; i++) {
        if (g_shell.job_table.jobs[i].job_id != 0) {
            pid_t pid = g_shell.job_table.jobs[i].process_id;
            
            /* Send SIGTERM first for graceful shutdown */
            if (kill(pid, SIGTERM) == 0) {
                /* Wait briefly for process to terminate */
                usleep(100000);  /* 100ms */
                
                /* Check if still running */
                if (kill(pid, 0) == 0) {
                    /* Force kill if still alive */
                    kill(pid, SIGKILL);
                }
            }
            
            /* Wait for process to be reaped */
            waitpid(pid, NULL, WNOHANG);
        }
    }
    
    pthread_mutex_unlock(&g_shell.job_table.lock);
}

/* Cleanup supervisor resources */
void supervisor_cleanup(void) {
    supervisor_terminate_all_jobs();
    pthread_mutex_destroy(&g_shell.job_table.lock);
}
