/*
 * ============================================================================
 * Pipeline Execution Module for CASH-X Shell
 * ============================================================================
 * Handles execution of multi-stage pipelines with proper pipe setup
 * and process coordination.
 * 
 * Each command in the pipeline runs in its own process with stdin/stdout
 * connected via pipes to adjacent commands.
 * ============================================================================
 */

#include "cashx.h"

/* Execute a complete pipeline of commands */
int pipes_execute_pipeline(Pipeline *pipeline) {
    if (!pipeline || pipeline->command_count == 0) {
        return -1;
    }
    
    int num_commands = pipeline->command_count;
    
    /* Allocate arrays for pipes and process IDs */
    int (*pipes)[2] = malloc(sizeof(int[2]) * (num_commands - 1));
    pid_t *pids = malloc(sizeof(pid_t) * num_commands);
    
    if (!pipes || !pids) {
        error_print("Failed to allocate memory for pipeline");
        if (pipes) free(pipes);
        if (pids) free(pids);
        return -1;
    }
    
    /* Create all pipes */
    for (int i = 0; i < num_commands - 1; i++) {
        if (pipe(pipes[i]) < 0) {
            error_print("Failed to create pipe: %s", strerror(errno));
            
            /* Close previously created pipes */
            for (int j = 0; j < i; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            
            free(pipes);
            free(pids);
            return -1;
        }
    }
    
    /* Fork processes for each command */
    for (int i = 0; i < num_commands; i++) {
        pids[i] = fork();
        
        if (pids[i] < 0) {
            error_print("Fork failed: %s", strerror(errno));
            
            /* Kill previously forked processes */
            for (int j = 0; j < i; j++) {
                kill(pids[j], SIGKILL);
            }
            
            /* Close all pipes */
            for (int j = 0; j < num_commands - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            
            free(pipes);
            free(pids);
            return -1;
        }
        
        if (pids[i] == 0) {
            /* Child process */
            
            /* Connect stdin to previous pipe (if not first command) */
            if (i > 0) {
                dup2(pipes[i - 1][0], STDIN_FILENO);
            }
            
            /* Connect stdout to next pipe (if not last command) */
            if (i < num_commands - 1) {
                dup2(pipes[i][1], STDOUT_FILENO);
            }
            
            /* Close all pipe file descriptors in child */
            for (int j = 0; j < num_commands - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            
            /* Apply I/O redirection if specified */
            redirection_apply(&pipeline->commands[i]);
            
            /* Execute command */
            if (is_builtin_command(pipeline->commands[i].argv[0])) {
                /* Built-in command */
                int result = execute_builtin(&pipeline->commands[i]);
                exit(result);
            } else {
                /* External command */
                execvp(pipeline->commands[i].argv[0], pipeline->commands[i].argv);
                error_print("%s: command not found", pipeline->commands[i].argv[0]);
                exit(127);
            }
        }
    }
    
    /* Parent process - close all pipes */
    for (int i = 0; i < num_commands - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    
    /* Wait for all child processes */
    int last_status = 0;
    for (int i = 0; i < num_commands; i++) {
        int status;
        waitpid(pids[i], &status, 0);
        
        if (i == num_commands - 1) {
            /* Save exit status of last command */
            if (WIFEXITED(status)) {
                last_status = WEXITSTATUS(status);
            }
        }
    }
    
    free(pipes);
    free(pids);
    
    return last_status;
}
