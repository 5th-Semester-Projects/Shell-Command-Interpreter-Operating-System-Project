/*
 * ============================================================================
 * CASH-X Shell - Main Entry Point
 * ============================================================================
 * Custom Advanced Shell - eXtended
 * 
 * Authors:
 *   - Muhammad Maauz Mansoor
 *   - Muhammad Zain Riaz
 *   - Zahid Zafar
 * 
 * Main program that initializes the shell environment and runs the
 * interactive command loop.
 * ============================================================================
 */

#include "cashx.h"
#include <stdarg.h>

/* Global shell context */
ShellContext g_shell;

/* Signal handler for SIGINT (Ctrl+C) */
void signal_handler_sigint(int signum) {
    (void)signum;
    
    /* Don't exit shell on Ctrl+C, just print newline and show prompt */
    printf("\n");
    shell_display_prompt();
    fflush(stdout);
}

/* Signal handler for SIGCHLD (child process status change) */
void signal_handler_sigchld(int signum) {
    (void)signum;
    
    /* Reap zombie processes */
    while (waitpid(-1, NULL, WNOHANG) > 0);
}

/* Setup signal handlers */
void signal_setup_handlers(void) {
    struct sigaction sa_int, sa_chld;
    
    /* SIGINT handler */
    sa_int.sa_handler = signal_handler_sigint;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa_int, NULL);
    
    /* SIGCHLD handler */
    sa_chld.sa_handler = signal_handler_sigchld;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa_chld, NULL);
}

/* Print shell banner */
void shell_print_banner(void) {
    printf("\n");
    printf(COLOR_CYAN COLOR_BOLD);
    printf("╔════════════════════════════════════════════════════════════╗\n");
    printf("║                                                            ║\n");
    printf("║              CASH-X Shell v%s                         ║\n", CASHX_VERSION);
    printf("║        Custom Advanced Shell - eXtended                   ║\n");
    printf("║                                                            ║\n");
    printf("║  Developed by:                                             ║\n");
    printf("║    • Muhammad Maauz Mansoor                                ║\n");
    printf("║    • Muhammad Zain Riaz                                    ║\n");
    printf("║    • Zahid Zafar                                           ║\n");
    printf("║                                                            ║\n");
    printf("║  Features: Multithreading | Shared Memory | IPC           ║\n");
    printf("║            Pipes | Redirection | Job Control               ║\n");
    printf("║                                                            ║\n");
    printf("║  Type 'exit' or 'quit' to exit the shell                  ║\n");
    printf("║                                                            ║\n");
    printf("╚════════════════════════════════════════════════════════════╝\n");
    printf(COLOR_RESET);
    printf("\n");
}

/* Display command prompt */
void shell_display_prompt(void) {
    /* Get current directory */
    char *dir = g_shell.current_dir;
    
    /* Shorten home directory to ~ */
    if (strncmp(dir, g_shell.home_dir, strlen(g_shell.home_dir)) == 0) {
        printf(COLOR_GREEN COLOR_BOLD "%s@%s" COLOR_RESET ":" 
               COLOR_BLUE COLOR_BOLD "~%s" COLOR_RESET "$ ", 
               g_shell.username, 
               g_shell.hostname, 
               dir + strlen(g_shell.home_dir));
    } else {
        printf(COLOR_GREEN COLOR_BOLD "%s@%s" COLOR_RESET ":" 
               COLOR_BLUE COLOR_BOLD "%s" COLOR_RESET "$ ", 
               g_shell.username, 
               g_shell.hostname, 
               dir);
    }
    
    fflush(stdout);
}

/* Initialize shell context */
void shell_initialize(void) {
    /* Initialize global context */
    memset(&g_shell, 0, sizeof(ShellContext));
    
    g_shell.shell_pid = getpid();
    g_shell.running = 1;
    g_shell.last_exit_status = 0;
    
    /* Get current directory */
    if (getcwd(g_shell.current_dir, sizeof(g_shell.current_dir)) == NULL) {
        error_print("Failed to get current directory");
        exit(1);
    }
    
    /* Get home directory */
    char *home = getenv("HOME");
    if (home) {
        strncpy(g_shell.home_dir, home, sizeof(g_shell.home_dir) - 1);
    } else {
        strcpy(g_shell.home_dir, "/");
    }
    
    /* Get username */
    char *user = getenv("USER");
    if (user) {
        strncpy(g_shell.username, user, sizeof(g_shell.username) - 1);
    } else {
        strcpy(g_shell.username, "user");
    }
    
    /* Get hostname */
    gethostname(g_shell.hostname, sizeof(g_shell.hostname));
    
    /* Initialize custom memory allocator */
    if (allocator_initialize(&g_shell.allocator, ALLOCATOR_POOL_SIZE) < 0) {
        error_print("Failed to initialize memory allocator");
        exit(1);
    }
    
    /* Initialize shared memory */
    if (shared_memory_init() < 0) {
        error_print("Failed to initialize shared memory");
        exit(1);
    }
    
    if (shared_memory_attach() < 0) {
        error_print("Failed to attach shared memory");
        exit(1);
    }
    
    /* Load command history from disk */
    char history_file[MAX_PATH_LEN];
    snprintf(history_file, sizeof(history_file), "%s/.cashx_history", g_shell.home_dir);
    history_load_from_disk(history_file);
    
    /* Initialize job supervisor */
    supervisor_initialize();
    
    /* Initialize interpreter */
    interpreter_init();
    
    /* Start background threads */
    logger_start();
    monitor_start();
    
    /* Setup signal handlers */
    signal_setup_handlers();
    
    /* Log shell startup */
    logger_enqueue("CASH-X shell started", 0);
}

/* Cleanup shell resources */
void shell_cleanup(void) {
    /* Log shutdown */
    logger_enqueue("CASH-X shell shutting down", 0);
    
    /* Save history to disk */
    char history_file[MAX_PATH_LEN];
    snprintf(history_file, sizeof(history_file), "%s/.cashx_history", g_shell.home_dir);
    history_save_to_disk(history_file);
    
    /* Stop background threads */
    logger_stop();
    monitor_stop();
    
    /* Cleanup interpreter */
    interpreter_cleanup();
    
    /* Cleanup supervisor and terminate background jobs */
    supervisor_cleanup();
    
    /* Detach and destroy shared memory */
    shared_memory_detach();
    shared_memory_destroy();
    
    /* Destroy memory allocator */
    allocator_destroy(&g_shell.allocator);
}

/* Main function */
int main(int argc, char **argv) {
    (void)argc;
    (void)argv;
    
    /* Initialize shell */
    shell_initialize();
    
    /* Display banner */
    shell_print_banner();
    
    /* Main command loop */
    char input[MAX_INPUT_SIZE];
    
    while (g_shell.running) {
        shell_display_prompt();
        
        /* Read input */
        if (fgets(input, sizeof(input), stdin) == NULL) {
            /* EOF (Ctrl+D) received */
            printf("\n");
            break;
        }
        
        /* Remove trailing newline */
        input[strcspn(input, "\n")] = '\0';
        
        /* Execute command */
        interpreter_execute_line(input);
    }
    
    /* Cleanup and exit */
    shell_cleanup();
    
    printf("Goodbye!\n");
    
    return g_shell.last_exit_status;
}

/* Helper: Trim whitespace from string */
void trim_whitespace(char *str) {
    if (!str) {
        return;
    }
    
    /* Trim leading whitespace */
    char *start = str;
    while (isspace(*start)) {
        start++;
    }
    
    /* Trim trailing whitespace */
    char *end = start + strlen(start) - 1;
    while (end > start && isspace(*end)) {
        end--;
    }
    
    *(end + 1) = '\0';
    
    /* Move trimmed string to beginning */
    if (start != str) {
        memmove(str, start, strlen(start) + 1);
    }
}

/* Helper: Expand tilde to home directory */
char *expand_tilde(const char *path) {
    static char expanded[MAX_PATH_LEN];
    
    if (path && path[0] == '~') {
        snprintf(expanded, sizeof(expanded), "%s%s", g_shell.home_dir, path + 1);
        return expanded;
    }
    
    return (char *)path;
}

/* Helper: Check if string is only whitespace */
int is_whitespace(const char *str) {
    if (!str) {
        return 1;
    }
    
    while (*str) {
        if (!isspace(*str)) {
            return 0;
        }
        str++;
    }
    
    return 1;
}

/* Helper: Get timestamp string */
void get_timestamp_string(char *buffer, size_t size) {
    time_t now = time(NULL);
    struct tm *tm_info = localtime(&now);
    strftime(buffer, size, "%Y-%m-%d %H:%M:%S", tm_info);
}

/* Error printing with color */
void error_print(const char *format, ...) {
    va_list args;
    fprintf(stderr, COLOR_RED "Error: " COLOR_RESET);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fprintf(stderr, "\n");
}

/* Warning printing with color */
void warning_print(const char *format, ...) {
    va_list args;
    fprintf(stderr, COLOR_YELLOW "Warning: " COLOR_RESET);
    va_start(args, format);
    vfprintf(stderr, format, args);
    va_end(args);
    fprintf(stderr, "\n");
}

/* Info printing with color */
void info_print(const char *format, ...) {
    va_list args;
    printf(COLOR_CYAN "Info: " COLOR_RESET);
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    printf("\n");
}
