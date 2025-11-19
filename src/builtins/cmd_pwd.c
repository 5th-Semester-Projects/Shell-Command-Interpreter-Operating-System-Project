/*
 * ============================================================================
 * Built-in Command: pwd (Print Working Directory)
 * ============================================================================
 * Displays the current working directory path
 * ============================================================================
 */

#include "cashx.h"

int builtin_pwd(char **args, int argc) {
    char path[MAX_PATH_LEN];
    
    if (getcwd(path, sizeof(path)) != NULL) {
        printf("%s\n", path);
        return 0;
    } else {
        error_print("pwd: %s", strerror(errno));
        return 1;
    }
}
