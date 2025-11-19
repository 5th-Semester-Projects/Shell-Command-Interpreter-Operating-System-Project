/*
 * ============================================================================
 * Process Management Module for CASH-X Shell
 * ============================================================================
 * Handles process creation, execution, and management
 * ============================================================================
 */

#include "cashx.h"

/* Create a child process */
pid_t process_create_child(void) {
    pid_t pid = fork();
    
    if (pid < 0) {
        error_print("Fork failed: %s", strerror(errno));
    }
    
    return pid;
}

/* Execute external command in current process (usually after fork) */
int process_execute_external(char **argv) {
    if (!argv || !argv[0]) {
        return -1;
    }
    
    execvp(argv[0], argv);
    
    /* If execvp returns, error occurred */
    error_print("%s: command not found", argv[0]);
    return -1;
}

/* Wait for foreground process to complete */
int process_wait_foreground(pid_t pid) {
    int status;
    
    if (waitpid(pid, &status, 0) < 0) {
        error_print("Wait failed: %s", strerror(errno));
        return -1;
    }
    
    if (WIFEXITED(status)) {
        return WEXITSTATUS(status);
    } else if (WIFSIGNALED(status)) {
        return 128 + WTERMSIG(status);
    }
    
    return 0;
}

/* Manage background process (add to job table) */
int process_manage_background(pid_t pid, const char *command) {
    return jobs_add(pid, command, 1);
}
