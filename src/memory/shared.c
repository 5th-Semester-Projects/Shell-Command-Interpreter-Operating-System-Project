/*
 * ============================================================================
 * Shared Memory Management Module for CASH-X Shell
 * ============================================================================
 * Implements shared memory segments for:
 *   - Command history
 *   - Environment variables
 * 
 * Uses System V IPC (shmget, shmat, shmdt, shmctl)
 * ============================================================================
 */

#include "cashx.h"

/* Initialize shared memory segments */
int shared_memory_init(void) {
    /* Create shared memory for history */
    g_shell.history_shm_id = shmget(SHM_HISTORY_KEY, 
                                     sizeof(SharedHistory), 
                                     IPC_CREAT | 0666);
    
    if (g_shell.history_shm_id < 0) {
        error_print("Failed to create history shared memory: %s", strerror(errno));
        return -1;
    }
    
    /* Create shared memory for environment */
    g_shell.env_shm_id = shmget(SHM_ENV_KEY, 
                                 sizeof(SharedEnvironment), 
                                 IPC_CREAT | 0666);
    
    if (g_shell.env_shm_id < 0) {
        error_print("Failed to create environment shared memory: %s", strerror(errno));
        
        /* Cleanup history segment */
        shmctl(g_shell.history_shm_id, IPC_RMID, NULL);
        return -1;
    }
    
    return 0;
}

/* Attach to shared memory segments */
int shared_memory_attach(void) {
    /* Attach history segment */
    g_shell.history = (SharedHistory *)shmat(g_shell.history_shm_id, NULL, 0);
    
    if (g_shell.history == (void *)-1) {
        error_print("Failed to attach history shared memory: %s", strerror(errno));
        return -1;
    }
    
    /* Initialize semaphore for history access */
    if (sem_init(&g_shell.history->access_sem, 1, 1) < 0) {
        error_print("Failed to initialize history semaphore: %s", strerror(errno));
        shmdt(g_shell.history);
        return -1;
    }
    
    /* Initialize history if new */
    if (g_shell.history->count == 0) {
        g_shell.history->current_index = 0;
        memset(g_shell.history->entries, 0, sizeof(g_shell.history->entries));
    }
    
    /* Attach environment segment */
    g_shell.environment = (SharedEnvironment *)shmat(g_shell.env_shm_id, NULL, 0);
    
    if (g_shell.environment == (void *)-1) {
        error_print("Failed to attach environment shared memory: %s", strerror(errno));
        shmdt(g_shell.history);
        return -1;
    }
    
    /* Initialize environment if new */
    if (g_shell.environment->count == 0) {
        memset(g_shell.environment->vars, 0, sizeof(g_shell.environment->vars));
        
        /* Copy system environment variables */
        extern char **environ;
        for (int i = 0; environ[i] != NULL && g_shell.environment->count < MAX_ENV_VARS; i++) {
            char *env_copy = strdup(environ[i]);
            char *equals = strchr(env_copy, '=');
            
            if (equals) {
                *equals = '\0';
                char *key = env_copy;
                char *value = equals + 1;
                
                env_set_variable(key, value);
            }
            
            free(env_copy);
        }
    }
    
    return 0;
}

/* Detach from shared memory segments */
void shared_memory_detach(void) {
    if (g_shell.history && g_shell.history != (void *)-1) {
        shmdt(g_shell.history);
        g_shell.history = NULL;
    }
    
    if (g_shell.environment && g_shell.environment != (void *)-1) {
        shmdt(g_shell.environment);
        g_shell.environment = NULL;
    }
}

/* Destroy shared memory segments (called on final exit) */
void shared_memory_destroy(void) {
    /* Destroy history semaphore */
    if (g_shell.history && g_shell.history != (void *)-1) {
        sem_destroy(&g_shell.history->access_sem);
    }
    
    /* Detach segments */
    shared_memory_detach();
    
    /* Remove shared memory segments */
    if (g_shell.history_shm_id >= 0) {
        shmctl(g_shell.history_shm_id, IPC_RMID, NULL);
    }
    
    if (g_shell.env_shm_id >= 0) {
        shmctl(g_shell.env_shm_id, IPC_RMID, NULL);
    }
}
