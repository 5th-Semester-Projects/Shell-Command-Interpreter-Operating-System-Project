/*
 * ============================================================================
 * Built-in Command: cd (Change Directory)
 * ============================================================================
 * Changes the current working directory with support for:
 *   - Absolute paths
 *   - Relative paths
 *   - Home directory (~)
 *   - Previous directory (-)
 * ============================================================================
 */

#include "cashx.h"

int builtin_cd(char **args, int argc) {
    char *target_dir = NULL;
    
    if (argc == 1) {
        /* No argument - go to home directory */
        target_dir = g_shell.home_dir;
    } else if (strcmp(args[1], "-") == 0) {
        /* Previous directory stored in OLDPWD */
        char *oldpwd = env_get_variable("OLDPWD");
        if (oldpwd) {
            target_dir = oldpwd;
            printf("%s\n", target_dir);
        } else {
            error_print("cd: OLDPWD not set");
            return 1;
        }
    } else if (args[1][0] == '~') {
        /* Expand tilde to home directory */
        target_dir = expand_tilde(args[1]);
    } else {
        target_dir = args[1];
    }
    
    if (!target_dir) {
        return 1;
    }
    
    /* Save current directory as OLDPWD */
    char current_path[MAX_PATH_LEN];
    if (getcwd(current_path, sizeof(current_path)) != NULL) {
        env_set_variable("OLDPWD", current_path);
    }
    
    /* Attempt directory change */
    if (chdir(target_dir) != 0) {
        error_print("cd: %s: %s", target_dir, strerror(errno));
        return 1;
    }
    
    /* Update shell's current directory */
    if (getcwd(g_shell.current_dir, sizeof(g_shell.current_dir)) == NULL) {
        error_print("cd: failed to get current directory");
        return 1;
    }
    
    /* Update PWD environment variable */
    env_set_variable("PWD", g_shell.current_dir);
    
    return 0;
}
