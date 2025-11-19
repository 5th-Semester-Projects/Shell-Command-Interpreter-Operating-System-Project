/*
 * ============================================================================
 * Logger Thread Module for CASH-X Shell
 * ============================================================================
 * Implements asynchronous logging using a dedicated pthread
 * 
 * Log messages are queued and written by a background thread to avoid
 * blocking the main shell execution.
 * ============================================================================
 */

#include "cashx.h"

/* Initialize log queue */
static void log_queue_init(LogQueue *queue) {
    memset(queue->messages, 0, sizeof(queue->messages));
    queue->head = 0;
    queue->tail = 0;
    queue->count = 0;
    queue->shutdown = 0;
    
    pthread_mutex_init(&queue->lock, NULL);
    pthread_cond_init(&queue->not_empty, NULL);
}

/* Enqueue a log message */
void logger_enqueue(const char *message, int level) {
    if (!message) {
        return;
    }
    
    pthread_mutex_lock(&g_shell.log_queue.lock);
    
    /* Check if queue is full */
    if (g_shell.log_queue.count >= 1000) {
        /* Drop oldest message */
        g_shell.log_queue.head = (g_shell.log_queue.head + 1) % 1000;
        g_shell.log_queue.count--;
    }
    
    /* Add new message at tail */
    int idx = g_shell.log_queue.tail;
    strncpy(g_shell.log_queue.messages[idx].message, message, MAX_INPUT_SIZE - 1);
    g_shell.log_queue.messages[idx].message[MAX_INPUT_SIZE - 1] = '\0';
    g_shell.log_queue.messages[idx].timestamp = time(NULL);
    g_shell.log_queue.messages[idx].level = level;
    
    g_shell.log_queue.tail = (g_shell.log_queue.tail + 1) % 1000;
    g_shell.log_queue.count++;
    
    /* Signal waiting thread */
    pthread_cond_signal(&g_shell.log_queue.not_empty);
    
    pthread_mutex_unlock(&g_shell.log_queue.lock);
}

/* Logger thread main function */
void *logger_thread_main(void *arg) {
    (void)arg;  /* Unused */
    
    /* Open log file */
    char log_path[MAX_PATH_LEN];
    snprintf(log_path, sizeof(log_path), "%s/.cashx_log", g_shell.home_dir);
    
    FILE *log_file = fopen(log_path, "a");
    if (!log_file) {
        fprintf(stderr, "Warning: Could not open log file\n");
        return NULL;
    }
    
    while (1) {
        pthread_mutex_lock(&g_shell.log_queue.lock);
        
        /* Wait for messages or shutdown signal */
        while (g_shell.log_queue.count == 0 && !g_shell.log_queue.shutdown) {
            pthread_cond_wait(&g_shell.log_queue.not_empty, &g_shell.log_queue.lock);
        }
        
        /* Check for shutdown */
        if (g_shell.log_queue.shutdown && g_shell.log_queue.count == 0) {
            pthread_mutex_unlock(&g_shell.log_queue.lock);
            break;
        }
        
        /* Dequeue message */
        if (g_shell.log_queue.count > 0) {
            int idx = g_shell.log_queue.head;
            LogMessage msg = g_shell.log_queue.messages[idx];
            
            g_shell.log_queue.head = (g_shell.log_queue.head + 1) % 1000;
            g_shell.log_queue.count--;
            
            pthread_mutex_unlock(&g_shell.log_queue.lock);
            
            /* Write to log file */
            char timestamp[64];
            struct tm *tm_info = localtime(&msg.timestamp);
            strftime(timestamp, sizeof(timestamp), "%Y-%m-%d %H:%M:%S", tm_info);
            
            const char *level_str[] = {"INFO", "WARN", "ERROR"};
            fprintf(log_file, "[%s] [%s] %s\n", 
                    timestamp, 
                    level_str[msg.level], 
                    msg.message);
            fflush(log_file);
        } else {
            pthread_mutex_unlock(&g_shell.log_queue.lock);
        }
    }
    
    fclose(log_file);
    return NULL;
}

/* Start the logger thread */
void logger_start(void) {
    log_queue_init(&g_shell.log_queue);
    
    if (pthread_create(&g_shell.logger_thread, NULL, logger_thread_main, NULL) != 0) {
        error_print("Failed to create logger thread");
    }
}

/* Stop the logger thread */
void logger_stop(void) {
    pthread_mutex_lock(&g_shell.log_queue.lock);
    g_shell.log_queue.shutdown = 1;
    pthread_cond_signal(&g_shell.log_queue.not_empty);
    pthread_mutex_unlock(&g_shell.log_queue.lock);
    
    /* Wait for thread to finish */
    pthread_join(g_shell.logger_thread, NULL);
    
    /* Cleanup */
    pthread_mutex_destroy(&g_shell.log_queue.lock);
    pthread_cond_destroy(&g_shell.log_queue.not_empty);
}
