/*
 * ============================================================================
 * Tokenizer Module for CASH-X Shell
 * ============================================================================
 * This module handles parsing of user input into structured command objects.
 * It supports:
 *   - Token splitting with proper quote handling
 *   - Pipeline parsing (commands separated by |)
 *   - I/O redirection detection (<, >, >>)
 *   - Background execution detection (&)
 * ============================================================================
 */

#include "cashx.h"

/* Helper: Check if character is a delimiter */
static int is_delimiter(char c) {
    return (c == ' ' || c == '\t' || c == '\n' || c == '\0');
}

/* Helper: Check if character is a special operator */
static int is_operator(char c) {
    return (c == '|' || c == '<' || c == '>' || c == '&');
}

/* Split input string into tokens, respecting quotes and escapes */
char **tokenizer_split_tokens(const char *input, int *token_count) {
    if (!input || !token_count) {
        return NULL;
    }
    
    char **tokens = malloc(sizeof(char *) * MAX_TOKEN_COUNT);
    if (!tokens) {
        return NULL;
    }
    
    int count = 0;
    int in_quotes = 0;
    char quote_char = '\0';
    
    char *buffer = malloc(MAX_INPUT_SIZE);
    if (!buffer) {
        free(tokens);
        return NULL;
    }
    
    int buf_idx = 0;
    int i = 0;
    
    while (input[i] != '\0' && count < MAX_TOKEN_COUNT) {
        /* Skip leading whitespace */
        while (is_delimiter(input[i]) && input[i] != '\0') {
            i++;
        }
        
        if (input[i] == '\0') {
            break;
        }
        
        buf_idx = 0;
        
        /* Parse token */
        while (input[i] != '\0') {
            /* Handle quotes */
            if ((input[i] == '"' || input[i] == '\'') && !in_quotes) {
                in_quotes = 1;
                quote_char = input[i];
                i++;
                continue;
            } else if (in_quotes && input[i] == quote_char) {
                in_quotes = 0;
                quote_char = '\0';
                i++;
                continue;
            }
            
            /* Handle escape sequences */
            if (input[i] == '\\' && input[i + 1] != '\0') {
                i++;
                buffer[buf_idx++] = input[i++];
                continue;
            }
            
            /* Break on delimiter if not in quotes */
            if (!in_quotes && is_delimiter(input[i])) {
                break;
            }
            
            buffer[buf_idx++] = input[i++];
        }
        
        if (buf_idx > 0) {
            buffer[buf_idx] = '\0';
            tokens[count] = strdup(buffer);
            count++;
        }
    }
    
    free(buffer);
    tokens[count] = NULL;
    *token_count = count;
    
    return tokens;
}

/* Parse a single command string into ParsedCommand structure */
ParsedCommand *tokenizer_parse_command(const char *cmd_str) {
    if (!cmd_str || strlen(cmd_str) == 0) {
        return NULL;
    }
    
    ParsedCommand *cmd = malloc(sizeof(ParsedCommand));
    if (!cmd) {
        return NULL;
    }
    
    /* Initialize structure */
    cmd->argv = NULL;
    cmd->argc = 0;
    cmd->input_file = NULL;
    cmd->output_file = NULL;
    cmd->append_mode = 0;
    cmd->background = 0;
    
    /* Tokenize the command */
    int token_count = 0;
    char **tokens = tokenizer_split_tokens(cmd_str, &token_count);
    
    if (!tokens || token_count == 0) {
        free(cmd);
        return NULL;
    }
    
    /* Allocate argv array */
    cmd->argv = malloc(sizeof(char *) * (MAX_TOKEN_COUNT + 1));
    if (!cmd->argv) {
        for (int i = 0; i < token_count; i++) {
            free(tokens[i]);
        }
        free(tokens);
        free(cmd);
        return NULL;
    }
    
    int arg_idx = 0;
    
    /* Process tokens looking for redirections and background operator */
    for (int i = 0; i < token_count; i++) {
        if (strcmp(tokens[i], "<") == 0 && i + 1 < token_count) {
            /* Input redirection */
            cmd->input_file = strdup(tokens[i + 1]);
            i++; /* Skip filename */
        } else if (strcmp(tokens[i], ">") == 0 && i + 1 < token_count) {
            /* Output redirection (overwrite) */
            cmd->output_file = strdup(tokens[i + 1]);
            cmd->append_mode = 0;
            i++; /* Skip filename */
        } else if (strcmp(tokens[i], ">>") == 0 && i + 1 < token_count) {
            /* Output redirection (append) */
            cmd->output_file = strdup(tokens[i + 1]);
            cmd->append_mode = 1;
            i++; /* Skip filename */
        } else if (strcmp(tokens[i], "&") == 0) {
            /* Background execution */
            cmd->background = 1;
        } else {
            /* Regular argument */
            cmd->argv[arg_idx++] = strdup(tokens[i]);
        }
        
        free(tokens[i]);
    }
    
    cmd->argv[arg_idx] = NULL;
    cmd->argc = arg_idx;
    
    free(tokens);
    
    return cmd;
}

/* Parse entire input line into pipeline structure */
Pipeline *tokenizer_parse_pipeline(const char *input) {
    if (!input || strlen(input) == 0) {
        return NULL;
    }
    
    Pipeline *pipeline = malloc(sizeof(Pipeline));
    if (!pipeline) {
        return NULL;
    }
    
    pipeline->commands = NULL;
    pipeline->command_count = 0;
    
    /* Split by pipe symbol */
    char *input_copy = strdup(input);
    if (!input_copy) {
        free(pipeline);
        return NULL;
    }
    
    /* Count pipes to determine command count */
    int pipe_count = 0;
    for (int i = 0; input_copy[i] != '\0'; i++) {
        if (input_copy[i] == '|') {
            pipe_count++;
        }
    }
    
    int cmd_count = pipe_count + 1;
    pipeline->commands = malloc(sizeof(ParsedCommand) * cmd_count);
    if (!pipeline->commands) {
        free(input_copy);
        free(pipeline);
        return NULL;
    }
    
    /* Parse each command segment */
    char *saveptr;
    char *token = strtok_r(input_copy, "|", &saveptr);
    int idx = 0;
    
    while (token != NULL && idx < cmd_count) {
        ParsedCommand *cmd = tokenizer_parse_command(token);
        if (cmd) {
            pipeline->commands[idx] = *cmd;
            free(cmd); /* Copy structure, free container */
            idx++;
        }
        token = strtok_r(NULL, "|", &saveptr);
    }
    
    pipeline->command_count = idx;
    free(input_copy);
    
    return pipeline;
}

/* Free memory allocated for a ParsedCommand */
void tokenizer_free_command(ParsedCommand *cmd) {
    if (!cmd) {
        return;
    }
    
    if (cmd->argv) {
        for (int i = 0; i < cmd->argc; i++) {
            if (cmd->argv[i]) {
                free(cmd->argv[i]);
            }
        }
        free(cmd->argv);
    }
    
    if (cmd->input_file) {
        free(cmd->input_file);
    }
    
    if (cmd->output_file) {
        free(cmd->output_file);
    }
}

/* Free memory allocated for a Pipeline */
void tokenizer_free_pipeline(Pipeline *pipeline) {
    if (!pipeline) {
        return;
    }
    
    if (pipeline->commands) {
        for (int i = 0; i < pipeline->command_count; i++) {
            tokenizer_free_command(&pipeline->commands[i]);
        }
        free(pipeline->commands);
    }
    
    free(pipeline);
}
