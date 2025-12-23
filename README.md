# CASH-X Shell - Custom Advanced Shell eXtended

**Version 1.0.0**

A modern, feature-rich Linux shell implementation built from scratch as an Operating Systems course project.

---

## 👥 Project Authors

- **Muhammad Maauz Mansoor**
- **Muhammad Zain Riaz**
- **Zahid Zafar**

---

## 📋 Project Overview

CASH-X (Custom Advanced Shell - eXtended) is a fully-functional Linux shell developed entirely in C, featuring advanced operating system concepts including:

- **Multithreading** with pthreads
- **Shared Memory** using System V IPC
- **Semaphores** for synchronization
- **Process Management** with fork/exec
- **Inter-Process Communication** (IPC)
- **Custom Memory Allocator**
- **Pipeline Support** with multiple stages
- **I/O Redirection**
- **Job Control** (foreground/background execution)

---

## 🏗️ Architecture

```
CASH-X Shell Architecture
═══════════════════════════════════════════════════════════════

┌─────────────────────────────────────────────────────────────┐
│                        Main Shell                           │
│  (Signal Handlers, Prompt Display, Command Loop)            │
└──────────────────┬──────────────────────────────────────────┘
                   │
    ┌──────────────┴──────────────┐
    │     Core Interpreter        │
    │  (Command Parser & Router)  │
    └──────────────┬──────────────┘
                   │
    ┌──────────────┴──────────────────────────────┐
    │                                              │
┌───▼────────┐                            ┌───────▼─────────┐
│ Tokenizer  │                            │   Executor      │
│ (Parsing)  │                            │ (Dispatch/Run)  │
└────────────┘                            └────┬────────────┘
                                               │
                ┌──────────────────────────────┼──────────────┐
                │                              │              │
         ┌──────▼─────────┐          ┌────────▼────────┐  ┌──▼────────┐
         │ Built-in Cmds  │          │  System Calls   │  │  Threads  │
         │ • cd, pwd      │          │  • fork/exec    │  │  • Logger │
         │ • echo, calc   │          │  • pipes        │  │  • Monitor│
         │ • search,count │          │  • redirection  │  └───────────┘
         │ • jobs, fg, bg │          │  • job control  │
         └────────────────┘          └────┬────────────┘
                                          │
                        ┌─────────────────┴─────────────────┐
                        │                                   │
                  ┌─────▼──────┐                  ┌─────────▼────────┐
                  │ Shared Mem │                  │  Custom Allocator│
                  │ • History  │                  │  (Memory Pool)   │
                  │ • Env Vars │                  └──────────────────┘
                  │ • Semaphore│
                  └────────────┘
```

---

## 🚀 Features

### 1. **Command Interpreter**

- Robust parsing of shell commands
- Token extraction with quote and escape sequence handling
- Support for command chaining and pipelining

### 2. **System Call Execution**

- External program execution via `execvp()`
- Process management with `fork()`, `wait()`, `waitpid()`
- Proper zombie process reaping

### 3. **Multithreading**

- **Logger Thread**: Asynchronous logging to disk
- **Monitor Thread**: Background job status monitoring
- Thread-safe operations with mutexes

### 4. **Shared Memory**

- Command history stored in shared memory
- Environment variables in shared memory
- Uses `shmget()`, `shmat()`, `shmdt()`, `shmctl()`

### 5. **Semaphores**

- History access protected by semaphores
- Uses `sem_init()`, `sem_wait()`, `sem_post()`
- Prevents race conditions in concurrent access

### 6. **Pipeline Support**

- Multi-stage command pipelines (`cmd1 | cmd2 | cmd3`)
- Proper pipe setup with `pipe()`, `dup2()`
- Correct process coordination

### 7. **I/O Redirection**

- Input redirection: `command < input.txt`
- Output redirection: `command > output.txt`
- Append mode: `command >> output.txt`
- Combination support: `command < in.txt > out.txt`

### 8. **Built-in Commands**

| Command                   | Description                                               |
| ------------------------- | --------------------------------------------------------- |
| `cd [dir]`                | Change directory (supports ~, -, absolute/relative paths) |
| `pwd`                     | Print working directory                                   |
| `echo [args]`             | Print text (supports $VAR expansion)                      |
| `calc <expr>`             | Calculator with +, -, \*, /, %, parentheses               |
| `search <pattern> [dir]`  | Recursive file search with wildcards                      |
| `count [-l/-w/-c] <file>` | Count lines/words/characters in file                      |
| `history [n]`             | Display command history                                   |
| `jobs`                    | List background jobs                                      |
| `fg <job_id>`             | Bring job to foreground                                   |
| `bg <job_id>`             | Continue job in background                                |
| `setenv <key> <val>`      | Set environment variable                                  |
| `getenv [key]`            | Get environment variable                                  |
| `exit` / `quit`           | Exit the shell                                            |

### 9. **Custom Memory Allocator**

- Pool-based allocation for parsing buffers
- First-fit allocation strategy
- Automatic coalescing to reduce fragmentation
- Thread-safe with mutex protection

### 10. **Job Control**

- Background execution with `&`
- Job tracking and status updates
- Supervisor process for cleanup on exit

---

## 📁 Project Structure

```
CASH-X/
├── include/
│   └── cashx.h                 # Main header file
├── src/
│   ├── main.c                  # Shell entry point
│   ├── core/
│   │   ├── interpreter.c       # Command interpretation
│   │   ├── executor.c          # Command execution engine
│   │   ├── tokenizer.c         # Input parsing
│   │   └── allocator.c         # Custom memory allocator
│   ├── builtins/
│   │   ├── cmd_cd.c           # cd command
│   │   ├── cmd_pwd.c          # pwd command
│   │   ├── cmd_echo.c         # echo command
│   │   ├── cmd_calc.c         # calc command (calculator)
│   │   ├── cmd_search.c       # search command (file finder)
│   │   ├── cmd_count.c        # count command (wc-like)
│   │   └── cmd_shell.c        # Shell control commands
│   ├── system/
│   │   ├── pipes.c            # Pipeline execution
│   │   ├── redirection.c      # I/O redirection
│   │   ├── processes.c        # Process management
│   │   ├── jobs.c             # Job control
│   │   └── supervisor.c       # Cleanup supervisor
│   ├── memory/
│   │   ├── shared.c           # Shared memory management
│   │   ├── env.c              # Environment variables
│   │   └── history.c          # Command history
│   └── threads/
│       ├── logger_thread.c    # Asynchronous logger
│       └── monitor_thread.c   # Job monitor
├── Makefile                    # Build system
└── README.md                   # This file
```

---

## 🛠️ Compilation & Installation

### Prerequisites

- GCC compiler (version 7.0 or higher)
- GNU Make
- Linux/Ubuntu operating system
- pthread library (usually included)

### Build Instructions

```bash
# Clone or navigate to the project directory
cd CASH-X

# Build the project
make

# Run the shell
./cashx

# Or build and run in one command
make run
```

### Build Options

```bash
# Debug build (with debug symbols and no optimizations)
make debug

# Release build (with optimizations)
make release

# Clean build artifacts
make clean

# Install to system (requires sudo)
make install

# Uninstall from system
make uninstall

# Memory leak checking with Valgrind
make valgrind
```

---

## 📖 Usage Examples

### Basic Commands

```bash
# Change directory
cashx$ cd /home/user/projects
cashx$ cd ~
cashx$ cd -

# Print working directory
cashx$ pwd
/home/user/projects

# Echo with variable expansion
cashx$ setenv NAME "CASH-X"
cashx$ echo Hello from $NAME
Hello from CASH-X

# Calculator
cashx$ calc 2 + 3 * 4
14
cashx$ calc (5 + 3) * 2
16
```

### File Operations

```bash
# Search for files recursively
cashx$ search "*.c" /home/user/project
/home/user/project/main.c
/home/user/project/src/utils.c
Found 2 matching file(s)

# Count lines/words/characters
cashx$ count -l myfile.txt
Lines: 150

cashx$ count myfile.txt
Lines: 150
Words: 720
Characters: 4532
```

### Pipelines

```bash
# Multi-stage pipeline
cashx$ ls -la | grep ".c" | count -l
Lines: 15

# With redirection
cashx$ cat file.txt | grep "error" > errors.txt
```

### I/O Redirection

```bash
# Input redirection
cashx$ count < input.txt

# Output redirection (overwrite)
cashx$ echo "Hello World" > output.txt

# Output redirection (append)
cashx$ echo "New line" >> output.txt

# Combined
cashx$ ./myprogram < input.txt > output.txt
```

### Background Jobs

```bash
# Run in background
cashx$ sleep 60 &
[1] 12345

# List jobs
cashx$ jobs
[1] Running    PID: 12345  sleep 60

# Bring to foreground
cashx$ fg 1
[1] sleep 60 (PID: 12345)

# Continue in background
cashx$ bg 1
[1] sleep 60 (PID: 12345) continued in background
```

### Command History

```bash
# View last 10 commands
cashx$ history 10
   1  2025-11-19 10:30:45  ls -la
   2  2025-11-19 10:31:02  cd /home
   3  2025-11-19 10:31:15  pwd
  ...
```

---

## 🔧 Technical Details

### Memory Management

CASH-X implements a custom memory allocator using a pool-based approach:

- **Pool Size**: 64KB pre-allocated memory
- **Allocation Strategy**: First-fit
- **Fragmentation Handling**: Automatic coalescing of adjacent free blocks
- **Thread Safety**: Protected by mutex locks

### Shared Memory

Two shared memory segments are created:

1. **History Segment** (Key: 0x1234)
   - Stores up to 1000 command entries
   - Protected by semaphore
2. **Environment Segment** (Key: 0x5678)
   - Stores up to 512 environment variables
   - Synchronized access

### Threading Model

- **Main Thread**: Command loop and user interaction
- **Logger Thread**: Asynchronous log writing to `~/.cashx_log`
- **Monitor Thread**: Polls background jobs every 500ms
- **Synchronization**: Mutexes, condition variables, semaphores

### Signal Handling

- **SIGINT (Ctrl+C)**: Caught to prevent shell exit
- **SIGCHLD**: Caught for zombie process reaping
- **Graceful Shutdown**: All background jobs terminated on exit

---

## 📊 Testing

### Test Suite

Run comprehensive tests:

```bash
# Test basic commands
./test_basic.sh

# Test pipelines
./test_pipelines.sh

# Test I/O redirection
./test_redirection.sh

# Test background jobs
./test_jobs.sh

# Memory leak testing
make valgrind
```

### Example Test Cases

1. **Pipeline Test**:

   ```bash
   echo "test data" | grep "test" | count -w
   ```

2. **Redirection Test**:

   ```bash
   ls -la > files.txt
   count < files.txt > result.txt
   ```

3. **Job Control Test**:

   ```bash
   sleep 100 &
   jobs
   fg 1
   ```

4. **Custom Command Test**:
   ```bash
   calc 2 + 3 * 4
   search "*.h" include/
   ```

---

## 🐛 Known Limitations

- Built-in commands in pipelines run in child processes (isolated from parent)
- Maximum 128 concurrent background jobs
- History limited to 1000 entries
- Custom allocator pool size is fixed at 64KB

---

## 📝 Development Notes

### Code Style

- Follows Linux kernel coding style
- Comprehensive comments for all functions
- Consistent naming conventions

### Error Handling

- All system calls checked for errors
- Graceful degradation on failure
- Color-coded error messages

### Future Enhancements

- Tab completion
- Command aliasing
- Shell scripting support
- Configuration file (.cashxrc)
- Advanced globbing patterns

---

## 📜 License

This project is developed as an educational assignment for Operating Systems course.

**Copyright © 2025 - All Rights Reserved**

---

## 🙏 Acknowledgments

This project demonstrates practical implementation of:

- Process management
- Inter-process communication
- Thread synchronization
- Memory management
- System programming in C

Developed as part of the Operating Systems course curriculum.

---

## 📧 Contact

For questions or feedback about this project:

- Muhammad Maauz Mansoor
- Muhammad Zain Riaz
- Zahid Zafar

**CASH-X Shell v1.0.0** - Custom Advanced Shell eXtended

---
