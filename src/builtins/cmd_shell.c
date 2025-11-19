/*
 * ============================================================================
 * Additional Built-in Commands for CASH-X Shell
 * ============================================================================
 * This file contains implementations for:
 *   - exit/quit: Exit the shell
 *   - history: Display command history
 *   - jobs: List background jobs
 *   - fg/bg: Job control commands
 *   - setenv/getenv: Environment variable management
 * ============================================================================
 */

#include "cashx.h"

/* Exit the shell */
int builtin_exit(char **args, int argc) {
    int exit_code = 0;
    
    if (argc > 1) {
        exit_code = atoi(args[1]);
    }
    
    printf("Exiting CASH-X shell...\n");
    g_shell.running = 0;
    
    return exit_code;
}

/* Display command history */
int builtin_history(char **args, int argc) {
    int count = 20;  /* Default: show last 20 commands */
    
    if (argc > 1) {
        count = atoi(args[1]);
        if (count <= 0) {
            count = 20;
        }
    }
    
    history_display(count);
    return 0;
}

/* List all background jobs */
int builtin_jobs(char **args, int argc) {
    jobs_list_all();
    return 0;
}

/* Bring job to foreground */
int builtin_fg(char **args, int argc) {
    if (argc < 2) {
        error_print("fg: usage: fg <job_id>");
        return 1;
    }
    
    int job_id = atoi(args[1]);
    JobRecord *job = jobs_find_by_id(job_id);
    
    if (!job) {
        error_print("fg: job %d not found", job_id);
        return 1;
    }
    
    printf("[%d] %s (PID: %d)\n", job->job_id, job->command, job->process_id);
    
    /* Send SIGCONT if job was stopped */
    if (job->status == JOB_STOPPED) {
        kill(job->process_id, SIGCONT);
    }
    
    /* Wait for job to complete */
    int status;
    waitpid(job->process_id, &status, 0);
    
    /* Remove from job table */
    jobs_remove(job_id);
    
    return 0;
}

/* Continue job in background */
int builtin_bg(char **args, int argc) {
    if (argc < 2) {
        error_print("bg: usage: bg <job_id>");
        return 1;
    }
    
    int job_id = atoi(args[1]);
    JobRecord *job = jobs_find_by_id(job_id);
    
    if (!job) {
        error_print("bg: job %d not found", job_id);
        return 1;
    }
    
    /* Send SIGCONT to continue execution */
    if (job->status == JOB_STOPPED) {
        kill(job->process_id, SIGCONT);
        job->status = JOB_RUNNING;
        printf("[%d] %s (PID: %d) continued in background\n", 
               job->job_id, job->command, job->process_id);
    } else {
        info_print("Job %d is already running", job_id);
    }
    
    return 0;
}

/* Set environment variable */
int builtin_setenv(char **args, int argc) {
    if (argc < 3) {
        error_print("setenv: usage: setenv <key> <value>");
        return 1;
    }
    
    return env_set_variable(args[1], args[2]);
}

/* Get environment variable */
int builtin_getenv(char **args, int argc) {
    if (argc < 2) {
        /* No argument - list all variables */
        env_list_all();
        return 0;
    }
    
    char *value = env_get_variable(args[1]);
    if (value) {
        printf("%s=%s\n", args[1], value);
        return 0;
    } else {
        error_print("getenv: %s: variable not set", args[1]);
        return 1;
    }
}
