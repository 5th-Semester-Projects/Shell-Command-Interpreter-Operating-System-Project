/*
 * ============================================================================
 * Command Interpreter Module for CASH-X Shell
 * ============================================================================
 * Main command interpretation engine that:
 *   - Reads user input
 *   - Parses into structured commands
 *   - Dispatches to executor
 *   - Manages command history
 * ============================================================================
 */

#include "cashx.h"

/* Initialize the interpreter subsystem */
void interpreter_init(void) {
    /* Nothing specific needed for now */
    /* Future: Could initialize command caching or auto-completion */
}

/* Execute a line of user input */
int interpreter_execute_line(const char *input) {
    if (!input) {
        return -1;
    }
    
    /* Create a working copy of input */
    char *input_copy = strdup(input);
    if (!input_copy) {
        return -1;
    }
    
    /* Trim whitespace */
    trim_whitespace(input_copy);
    
    /* Ignore empty lines and comments */
    if (strlen(input_copy) == 0 || input_copy[0] == '#') {
        free(input_copy);
        return 0;
    }
    
    /* Add to history (in shared memory with semaphore protection) */
    history_add_entry(input_copy);
    
    /* Log the command execution */
    char log_msg[MAX_INPUT_SIZE];
    snprintf(log_msg, sizeof(log_msg), "Executing: %s", input_copy);
    logger_enqueue(log_msg, 0);  /* 0 = INFO level */
    
    /* Parse the input into a pipeline structure */
    Pipeline *pipeline = tokenizer_parse_pipeline(input_copy);
    free(input_copy);
    
    if (!pipeline) {
        error_print("Failed to parse command");
        return -1;
    }
    
    /* Execute the pipeline */
    int result = executor_run_pipeline(pipeline);
    
    /* Store last exit status */
    g_shell.last_exit_status = result;
    
    /* Cleanup */
    tokenizer_free_pipeline(pipeline);
    
    return result;
}

/* Cleanup interpreter resources */
void interpreter_cleanup(void) {
    /* Nothing specific needed for now */
}
