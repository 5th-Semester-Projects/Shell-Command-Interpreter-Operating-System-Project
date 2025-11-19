/*
 * ============================================================================
 * History Management Module for CASH-X Shell
 * ============================================================================
 * Manages command history in shared memory with semaphore protection
 * ============================================================================
 */

#include "cashx.h"

/* Add command to history (with semaphore protection) */
int history_add_entry(const char *command) {
    if (!command || strlen(command) == 0) {
        return -1;
    }
    
    if (!g_shell.history) {
        return -1;
    }
    
    /* Acquire semaphore */
    sem_wait(&g_shell.history->access_sem);
    
    /* Add entry at current index */
    int idx = g_shell.history->current_index;
    strncpy(g_shell.history->entries[idx].command, command, MAX_INPUT_SIZE - 1);
    g_shell.history->entries[idx].command[MAX_INPUT_SIZE - 1] = '\0';
    g_shell.history->entries[idx].timestamp = time(NULL);
    
    /* Update index (circular buffer) */
    g_shell.history->current_index = (idx + 1) % MAX_HISTORY_SIZE;
    
    /* Update count (up to max) */
    if (g_shell.history->count < MAX_HISTORY_SIZE) {
        g_shell.history->count++;
    }
    
    /* Release semaphore */
    sem_post(&g_shell.history->access_sem);
    
    return 0;
}

/* Display command history */
void history_display(int count) {
    if (!g_shell.history) {
        error_print("History not available");
        return;
    }
    
    /* Acquire semaphore */
    sem_wait(&g_shell.history->access_sem);
    
    int total = g_shell.history->count;
    if (count > total) {
        count = total;
    }
    
    /* Calculate starting index */
    int start_idx;
    if (total < MAX_HISTORY_SIZE) {
        start_idx = (total - count + MAX_HISTORY_SIZE) % MAX_HISTORY_SIZE;
    } else {
        start_idx = (g_shell.history->current_index - count + MAX_HISTORY_SIZE) % MAX_HISTORY_SIZE;
    }
    
    /* Display entries */
    for (int i = 0; i < count; i++) {
        int idx = (start_idx + i) % MAX_HISTORY_SIZE;
        
        printf("%4d  %s\n", 
               total - count + i + 1, 
               g_shell.history->entries[idx].command);
    }
    
    /* Release semaphore */
    sem_post(&g_shell.history->access_sem);
}

/* Get specific history entry */
char *history_get_entry(int index) {
    if (!g_shell.history || index < 1 || index > g_shell.history->count) {
        return NULL;
    }
    
    /* Acquire semaphore */
    sem_wait(&g_shell.history->access_sem);
    
    /* Calculate actual index */
    int total = g_shell.history->count;
    int idx;
    
    if (total < MAX_HISTORY_SIZE) {
        idx = index - 1;
    } else {
        idx = (g_shell.history->current_index + index - total - 1 + MAX_HISTORY_SIZE) % MAX_HISTORY_SIZE;
    }
    
    char *command = strdup(g_shell.history->entries[idx].command);
    
    /* Release semaphore */
    sem_post(&g_shell.history->access_sem);
    
    return command;
}

/* Save history to disk file */
int history_save_to_disk(const char *filename) {
    if (!g_shell.history || !filename) {
        return -1;
    }
    
    FILE *file = fopen(filename, "w");
    if (!file) {
        error_print("Cannot open history file for writing: %s", strerror(errno));
        return -1;
    }
    
    /* Acquire semaphore */
    sem_wait(&g_shell.history->access_sem);
    
    int total = g_shell.history->count;
    int start_idx = 0;
    
    if (total >= MAX_HISTORY_SIZE) {
        start_idx = g_shell.history->current_index;
    }
    
    for (int i = 0; i < total; i++) {
        int idx = (start_idx + i) % MAX_HISTORY_SIZE;
        fprintf(file, "%s\n", g_shell.history->entries[idx].command);
    }
    
    /* Release semaphore */
    sem_post(&g_shell.history->access_sem);
    
    fclose(file);
    return 0;
}

/* Load history from disk file */
int history_load_from_disk(const char *filename) {
    if (!g_shell.history || !filename) {
        return -1;
    }
    
    FILE *file = fopen(filename, "r");
    if (!file) {
        /* File doesn't exist - not an error */
        return 0;
    }
    
    char line[MAX_INPUT_SIZE];
    
    while (fgets(line, sizeof(line), file) != NULL) {
        /* Remove trailing newline */
        size_t len = strlen(line);
        if (len > 0 && line[len - 1] == '\n') {
            line[len - 1] = '\0';
        }
        
        history_add_entry(line);
    }
    
    fclose(file);
    return 0;
}
