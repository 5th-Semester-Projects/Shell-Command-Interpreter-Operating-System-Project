/*
 * ============================================================================
 * Environment Variable Management Module for CASH-X Shell
 * ============================================================================
 * Manages environment variables in shared memory
 * ============================================================================
 */

#include "cashx.h"

/* Set environment variable */
int env_set_variable(const char *key, const char *value) {
    if (!key || !value || !g_shell.environment) {
        return -1;
    }
    
    /* Check if variable already exists */
    for (int i = 0; i < g_shell.environment->count; i++) {
        if (strcmp(g_shell.environment->vars[i].key, key) == 0) {
            /* Update existing variable */
            strncpy(g_shell.environment->vars[i].value, value, 1023);
            g_shell.environment->vars[i].value[1023] = '\0';
            
            /* Also update system environment */
            setenv(key, value, 1);
            return 0;
        }
    }
    
    /* Add new variable */
    if (g_shell.environment->count >= MAX_ENV_VARS) {
        error_print("Maximum environment variables reached");
        return -1;
    }
    
    int idx = g_shell.environment->count;
    strncpy(g_shell.environment->vars[idx].key, key, 255);
    g_shell.environment->vars[idx].key[255] = '\0';
    strncpy(g_shell.environment->vars[idx].value, value, 1023);
    g_shell.environment->vars[idx].value[1023] = '\0';
    
    g_shell.environment->count++;
    
    /* Also update system environment */
    setenv(key, value, 1);
    
    return 0;
}

/* Get environment variable */
char *env_get_variable(const char *key) {
    if (!key || !g_shell.environment) {
        return NULL;
    }
    
    /* Search in shared environment */
    for (int i = 0; i < g_shell.environment->count; i++) {
        if (strcmp(g_shell.environment->vars[i].key, key) == 0) {
            return g_shell.environment->vars[i].value;
        }
    }
    
    /* Fallback to system getenv */
    return getenv(key);
}

/* List all environment variables */
void env_list_all(void) {
    if (!g_shell.environment) {
        error_print("Environment not available");
        return;
    }
    
    for (int i = 0; i < g_shell.environment->count; i++) {
        printf("%s=%s\n", 
               g_shell.environment->vars[i].key, 
               g_shell.environment->vars[i].value);
    }
}

/* Unset environment variable */
int env_unset_variable(const char *key) {
    if (!key || !g_shell.environment) {
        return -1;
    }
    
    /* Find and remove variable */
    for (int i = 0; i < g_shell.environment->count; i++) {
        if (strcmp(g_shell.environment->vars[i].key, key) == 0) {
            /* Shift remaining variables */
            for (int j = i; j < g_shell.environment->count - 1; j++) {
                g_shell.environment->vars[j] = g_shell.environment->vars[j + 1];
            }
            
            g_shell.environment->count--;
            
            /* Also unset from system environment */
            unsetenv(key);
            return 0;
        }
    }
    
    return -1;
}
