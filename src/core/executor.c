/*
 * ============================================================================
 * Command Executor Module for CASH-X Shell
 * ============================================================================
 * This module handles the actual execution of parsed commands including:
 *   - Built-in command execution
 *   - External program execution via fork/exec
 *   - Pipeline execution with proper process coordination
 *   - I/O redirection setup
 * ============================================================================
 */

#include "cashx.h"

/* Execute a single parsed command */
int executor_run_command(ParsedCommand *cmd) {
    if (!cmd || !cmd->argv || cmd->argc == 0) {
        return -1;
    }
    
    /* Check if it's a built-in command */
    if (is_builtin_command(cmd->argv[0])) {
        return execute_builtin(cmd);
    }
    
    /* Execute as external command */
    return executor_run_external(cmd);
}

/* Execute an external command with fork/exec */
int executor_run_external(ParsedCommand *cmd) {
    if (!cmd || !cmd->argv || cmd->argc == 0) {
        return -1;
    }
    
    pid_t pid = fork();
    
    if (pid < 0) {
        error_print("Fork failed: %s", strerror(errno));
        return -1;
    }
    
    if (pid == 0) {
        /* Child process */
        
        /* Apply I/O redirection if specified */
        if (redirection_apply(cmd) < 0) {
            exit(EXIT_FAILURE);
        }
        
        /* Execute the command */
        execvp(cmd->argv[0], cmd->argv);
        
        /* If execvp returns, an error occurred */
        error_print("%s: command not found", cmd->argv[0]);
        exit(127);
    } else {
        /* Parent process */
        
        if (cmd->background) {
            /* Background execution - add to job table */
            jobs_add(pid, cmd->argv[0], 1);
            info_print("[Job] Started background process: PID %d", pid);
            return 0;
        } else {
            /* Foreground execution - wait for completion */
            int status;
            waitpid(pid, &status, 0);
            
            if (WIFEXITED(status)) {
                return WEXITSTATUS(status);
            } else if (WIFSIGNALED(status)) {
                info_print("Process terminated by signal %d", WTERMSIG(status));
                return 128 + WTERMSIG(status);
            }
        }
    }
    
    return 0;
}

/* Execute a pipeline of commands connected via pipes */
int executor_run_pipeline(Pipeline *pipeline) {
    if (!pipeline || pipeline->command_count == 0) {
        return -1;
    }
    
    /* Single command - no pipe needed */
    if (pipeline->command_count == 1) {
        return executor_run_command(&pipeline->commands[0]);
    }
    
    /* Multiple commands - setup pipe chain */
    return pipes_execute_pipeline(pipeline);
}

/* Execute built-in commands */
int execute_builtin(ParsedCommand *cmd) {
    if (!cmd || !cmd->argv || cmd->argc == 0) {
        return -1;
    }
    
    char *cmd_name = cmd->argv[0];
    
    /* Dispatch to appropriate built-in handler */
    if (strcmp(cmd_name, "cd") == 0) {
        return builtin_cd(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "pwd") == 0) {
        return builtin_pwd(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "echo") == 0) {
        return builtin_echo(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "calc") == 0) {
        return builtin_calc(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "search") == 0) {
        return builtin_search(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "count") == 0) {
        return builtin_count(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "exit") == 0 || strcmp(cmd_name, "quit") == 0) {
        return builtin_exit(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "history") == 0) {
        return builtin_history(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "jobs") == 0) {
        return builtin_jobs(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "fg") == 0) {
        return builtin_fg(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "bg") == 0) {
        return builtin_bg(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "setenv") == 0) {
        return builtin_setenv(cmd->argv, cmd->argc);
    } else if (strcmp(cmd_name, "getenv") == 0) {
        return builtin_getenv(cmd->argv, cmd->argc);
    }
    
    return -1;
}

/* Check if a command is a built-in */
int is_builtin_command(const char *cmd) {
    if (!cmd) {
        return 0;
    }
    
    const char *builtins[] = {
        "cd", "pwd", "echo", "calc", "search", "count",
        "exit", "quit", "history", "jobs", "fg", "bg",
        "setenv", "getenv", NULL
    };
    
    for (int i = 0; builtins[i] != NULL; i++) {
        if (strcmp(cmd, builtins[i]) == 0) {
            return 1;
        }
    }
    
    return 0;
}
