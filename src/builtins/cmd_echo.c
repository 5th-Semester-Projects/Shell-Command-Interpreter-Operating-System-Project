/*
 * ============================================================================
 * Built-in Command: echo
 * ============================================================================
 * Prints arguments to standard output with support for:
 *   - Multiple arguments with space separation
 *   - Environment variable expansion ($VAR)
 *   - Escape sequences (\n, \t, etc.)
 * ============================================================================
 */

#include "cashx.h"

int builtin_echo(char **args, int argc) {
    int newline = 1;
    int start_idx = 1;
    
    /* Check for -n flag (no trailing newline) */
    if (argc > 1 && strcmp(args[1], "-n") == 0) {
        newline = 0;
        start_idx = 2;
    }
    
    for (int i = start_idx; i < argc; i++) {
        char *arg = args[i];
        
        /* Handle environment variable expansion */
        if (arg[0] == '$') {
            char *var_name = arg + 1;
            char *value = env_get_variable(var_name);
            if (value) {
                printf("%s", value);
            }
        } else {
            /* Process escape sequences */
            for (int j = 0; arg[j] != '\0'; j++) {
                if (arg[j] == '\\' && arg[j + 1] != '\0') {
                    j++;
                    switch (arg[j]) {
                        case 'n': printf("\n"); break;
                        case 't': printf("\t"); break;
                        case 'r': printf("\r"); break;
                        case '\\': printf("\\"); break;
                        default: printf("%c", arg[j]); break;
                    }
                } else {
                    printf("%c", arg[j]);
                }
            }
        }
        
        /* Print space between arguments */
        if (i < argc - 1) {
            printf(" ");
        }
    }
    
    if (newline) {
        printf("\n");
    }
    
    return 0;
}
