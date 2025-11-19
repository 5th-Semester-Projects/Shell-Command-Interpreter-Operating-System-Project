/*
 * ============================================================================
 * I/O Redirection Module for CASH-X Shell
 * ============================================================================
 * Handles input and output redirection for commands using dup2() system call
 * 
 * Supports:
 *   - Input redirection: < file
 *   - Output redirection: > file (overwrite)
 *   - Output redirection: >> file (append)
 * ============================================================================
 */

#include "cashx.h"

/* Setup input redirection from file */
int redirection_setup_input(const char *filename) {
    if (!filename) {
        return -1;
    }
    
    int fd = open(filename, O_RDONLY);
    if (fd < 0) {
        error_print("Cannot open input file '%s': %s", filename, strerror(errno));
        return -1;
    }
    
    /* Redirect stdin to file */
    if (dup2(fd, STDIN_FILENO) < 0) {
        error_print("Failed to redirect input: %s", strerror(errno));
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

/* Setup output redirection to file */
int redirection_setup_output(const char *filename, int append) {
    if (!filename) {
        return -1;
    }
    
    int flags = O_WRONLY | O_CREAT;
    
    if (append) {
        flags |= O_APPEND;
    } else {
        flags |= O_TRUNC;
    }
    
    int fd = open(filename, flags, 0644);
    if (fd < 0) {
        error_print("Cannot open output file '%s': %s", filename, strerror(errno));
        return -1;
    }
    
    /* Redirect stdout to file */
    if (dup2(fd, STDOUT_FILENO) < 0) {
        error_print("Failed to redirect output: %s", strerror(errno));
        close(fd);
        return -1;
    }
    
    close(fd);
    return 0;
}

/* Apply all redirections specified in command */
int redirection_apply(ParsedCommand *cmd) {
    if (!cmd) {
        return -1;
    }
    
    /* Apply input redirection */
    if (cmd->input_file) {
        if (redirection_setup_input(cmd->input_file) < 0) {
            return -1;
        }
    }
    
    /* Apply output redirection */
    if (cmd->output_file) {
        if (redirection_setup_output(cmd->output_file, cmd->append_mode) < 0) {
            return -1;
        }
    }
    
    return 0;
}

/* Restore stdin and stdout from saved file descriptors */
void redirection_restore(int saved_stdin, int saved_stdout) {
    if (saved_stdin >= 0) {
        dup2(saved_stdin, STDIN_FILENO);
        close(saved_stdin);
    }
    
    if (saved_stdout >= 0) {
        dup2(saved_stdout, STDOUT_FILENO);
        close(saved_stdout);
    }
}
