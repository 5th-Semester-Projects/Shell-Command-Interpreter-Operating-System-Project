/*
 * ============================================================================
 * CASH-X: Custom Advanced Shell - eXtended
 * ============================================================================
 * A modern, feature-rich Linux shell implementation
 * 
 * Authors:
 *   - Muhammad Maauz Mansoor
 *   - Muhammad Zain Riaz
 *   - Zahid Zafar
 * 
 * Description:
 *   CASH-X is a comprehensive shell implementation featuring multithreading,
 *   shared memory management, custom memory allocation, pipe support, I/O
 *   redirection, and a rich set of built-in commands.
 * 
 * Copyright (c) 2025 - All Rights Reserved
 * ============================================================================
 */

#ifndef CASHX_H
#define CASHX_H

/* ============================= INCLUDES ================================== */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/wait.h>
#include <sys/stat.h>
#include <sys/ipc.h>
#include <sys/shm.h>
#include <fcntl.h>
#include <errno.h>
#include <signal.h>
#include <pthread.h>
#include <semaphore.h>
#include <limits.h>
#include <dirent.h>
#include <pwd.h>
#include <time.h>
#include <ctype.h>
#include <stdarg.h>

/* ============================= CONSTANTS ================================= */
#define CASHX_VERSION "1.0.0"
#define MAX_INPUT_SIZE 4096
#define MAX_TOKEN_COUNT 256
#define MAX_PATH_LEN 2048
#define MAX_JOBS 128
#define MAX_HISTORY_SIZE 1000
#define MAX_ENV_VARS 512
#define PROMPT_BUFFER_SIZE 512

/* Memory allocator constants */
#define ALLOCATOR_POOL_SIZE (1024 * 64)  /* 64KB allocation pool */
#define ALLOCATOR_BLOCK_SIZE 32

/* Shared memory keys */
#define SHM_HISTORY_KEY 0x1234
#define SHM_ENV_KEY 0x5678

/* Color codes for enhanced terminal output */
#define COLOR_RESET "\033[0m"
#define COLOR_RED "\033[31m"
#define COLOR_GREEN "\033[32m"
#define COLOR_YELLOW "\033[33m"
#define COLOR_BLUE "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN "\033[36m"
#define COLOR_BOLD "\033[1m"

/* ============================= DATA STRUCTURES =========================== */

/* Job status enumeration */
typedef enum {
    JOB_RUNNING,
    JOB_STOPPED,
    JOB_COMPLETED,
    JOB_TERMINATED
} JobStatus;

/* Structure representing a background job */
typedef struct {
    int job_id;              /* Unique job identifier */
    pid_t process_id;        /* Process ID of the job */
    char command[MAX_INPUT_SIZE];  /* Command string */
    JobStatus status;        /* Current job status */
    time_t start_time;       /* Job start timestamp */
} JobRecord;

/* Global job table */
typedef struct {
    JobRecord jobs[MAX_JOBS];
    int active_count;
    pthread_mutex_t lock;
} JobTable;

/* Command structure after parsing */
typedef struct {
    char **argv;             /* Argument vector */
    int argc;                /* Argument count */
    char *input_file;        /* Input redirection file */
    char *output_file;       /* Output redirection file */
    int append_mode;         /* Append flag for output */
    int background;          /* Background execution flag */
} ParsedCommand;

/* Pipeline structure for piped commands */
typedef struct {
    ParsedCommand *commands;
    int command_count;
} Pipeline;

/* History entry stored in shared memory */
typedef struct {
    char command[MAX_INPUT_SIZE];
    time_t timestamp;
} HistoryEntry;

/* Shared history structure */
typedef struct {
    HistoryEntry entries[MAX_HISTORY_SIZE];
    int count;
    int current_index;
    sem_t access_sem;
} SharedHistory;

/* Environment variable storage in shared memory */
typedef struct {
    char key[256];
    char value[1024];
} EnvVariable;

typedef struct {
    EnvVariable vars[MAX_ENV_VARS];
    int count;
} SharedEnvironment;

/* Custom memory allocator structure */
typedef struct MemoryBlock {
    size_t size;
    int is_free;
    struct MemoryBlock *next;
} MemoryBlock;

typedef struct {
    void *pool;
    size_t pool_size;
    MemoryBlock *free_list;
    pthread_mutex_t lock;
} MemoryAllocator;

/* Logger message structure */
typedef struct {
    char message[MAX_INPUT_SIZE];
    time_t timestamp;
    int level;  /* 0=INFO, 1=WARN, 2=ERROR */
} LogMessage;

/* Thread-safe log queue */
typedef struct {
    LogMessage messages[1000];
    int head;
    int tail;
    int count;
    pthread_mutex_t lock;
    pthread_cond_t not_empty;
    int shutdown;
} LogQueue;

/* Shell context - global state */
typedef struct {
    char current_dir[MAX_PATH_LEN];
    char home_dir[MAX_PATH_LEN];
    char hostname[256];
    char username[256];
    pid_t shell_pid;
    int last_exit_status;
    int running;
    
    /* Shared memory IDs */
    int history_shm_id;
    int env_shm_id;
    
    /* Shared memory pointers */
    SharedHistory *history;
    SharedEnvironment *environment;
    
    /* Job management */
    JobTable job_table;
    
    /* Memory allocator */
    MemoryAllocator allocator;
    
    /* Logging */
    LogQueue log_queue;
    pthread_t logger_thread;
    pthread_t monitor_thread;
    
} ShellContext;

/* Global shell context */
extern ShellContext g_shell;

/* ============================= CORE FUNCTIONS ============================ */

/* Interpreter - Command parsing and dispatch */
void interpreter_init(void);
int interpreter_execute_line(const char *input);
void interpreter_cleanup(void);

/* Executor - Command execution engine */
int executor_run_command(ParsedCommand *cmd);
int executor_run_pipeline(Pipeline *pipeline);
int executor_run_external(ParsedCommand *cmd);

/* Tokenizer - Input parsing */
Pipeline *tokenizer_parse_pipeline(const char *input);
ParsedCommand *tokenizer_parse_command(const char *cmd_str);
void tokenizer_free_pipeline(Pipeline *pipeline);
void tokenizer_free_command(ParsedCommand *cmd);
char **tokenizer_split_tokens(const char *input, int *token_count);

/* Custom Memory Allocator */
int allocator_initialize(MemoryAllocator *alloc, size_t pool_size);
void *allocator_malloc(MemoryAllocator *alloc, size_t size);
void allocator_free(MemoryAllocator *alloc, void *ptr);
void allocator_destroy(MemoryAllocator *alloc);

/* ============================= BUILTIN COMMANDS ========================== */

int builtin_cd(char **args, int argc);
int builtin_pwd(char **args, int argc);
int builtin_echo(char **args, int argc);
int builtin_calc(char **args, int argc);
int builtin_search(char **args, int argc);
int builtin_count(char **args, int argc);
int builtin_exit(char **args, int argc);
int builtin_history(char **args, int argc);
int builtin_jobs(char **args, int argc);
int builtin_fg(char **args, int argc);
int builtin_bg(char **args, int argc);
int builtin_setenv(char **args, int argc);
int builtin_getenv(char **args, int argc);

/* Check if command is builtin */
int is_builtin_command(const char *cmd);
int execute_builtin(ParsedCommand *cmd);

/* ============================= SYSTEM FUNCTIONS ========================== */

/* Pipes - Multi-stage pipeline support */
int pipes_execute_pipeline(Pipeline *pipeline);
int pipes_setup_pipe_chain(ParsedCommand *cmds, int count);

/* Redirection - I/O redirection handler */
int redirection_setup_input(const char *filename);
int redirection_setup_output(const char *filename, int append);
int redirection_apply(ParsedCommand *cmd);
void redirection_restore(int saved_stdin, int saved_stdout);

/* Process Management */
pid_t process_create_child(void);
int process_execute_external(char **argv);
int process_wait_foreground(pid_t pid);
int process_manage_background(pid_t pid, const char *command);

/* Job Control */
int jobs_add(pid_t pid, const char *command, int background);
int jobs_remove(int job_id);
int jobs_update_status(pid_t pid, JobStatus status);
JobRecord *jobs_find_by_id(int job_id);
JobRecord *jobs_find_by_pid(pid_t pid);
void jobs_list_all(void);
void jobs_cleanup_completed(void);

/* Supervisor - Background job supervisor */
void supervisor_initialize(void);
void supervisor_cleanup(void);
void supervisor_terminate_all_jobs(void);

/* ============================= MEMORY MANAGEMENT ========================= */

/* Shared Memory Operations */
int shared_memory_init(void);
int shared_memory_attach(void);
void shared_memory_detach(void);
void shared_memory_destroy(void);

/* History Management */
int history_add_entry(const char *command);
void history_display(int count);
char *history_get_entry(int index);
int history_save_to_disk(const char *filename);
int history_load_from_disk(const char *filename);

/* Environment Variable Management */
int env_set_variable(const char *key, const char *value);
char *env_get_variable(const char *key);
void env_list_all(void);
int env_unset_variable(const char *key);

/* ============================= THREADING ================================= */

/* Logger Thread - Asynchronous logging */
void *logger_thread_main(void *arg);
void logger_start(void);
void logger_stop(void);
void logger_enqueue(const char *message, int level);

/* Monitor Thread - Background job monitoring */
void *monitor_thread_main(void *arg);
void monitor_start(void);
void monitor_stop(void);

/* ============================= UTILITY FUNCTIONS ========================= */

/* Shell initialization and cleanup */
void shell_initialize(void);
void shell_cleanup(void);
void shell_print_banner(void);
void shell_display_prompt(void);

/* Signal handlers */
void signal_handler_sigint(int signum);
void signal_handler_sigchld(int signum);
void signal_setup_handlers(void);

/* Helper functions */
void trim_whitespace(char *str);
char *expand_tilde(const char *path);
int is_whitespace(const char *str);
void get_timestamp_string(char *buffer, size_t size);

/* Error handling */
void error_print(const char *format, ...);
void warning_print(const char *format, ...);
void info_print(const char *format, ...);

#endif /* CASHX_H */
