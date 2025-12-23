# Development Notes

## About IntelliSense Warnings

This project is designed for **Linux/Unix systems**. When editing on Windows, you may see IntelliSense warnings about missing headers like `sys/utsname.h`. These are **expected and can be ignored** as:

1. The code is meant to be **compiled and run on Linux** (Ubuntu/VMware)
2. These headers are Linux-specific and not available on Windows
3. The project compiles successfully on Linux systems

## Building and Running

### On Linux (Ubuntu/VMware):

```bash
make
./cashx
```

### Code Quality Warnings

The CppCheck warnings about "unused struct members" are **informational only**. These struct members are used in the modular architecture:

- They provide a complete data structure interface
- Different modules use different fields
- This is intentional design for extensibility

## Testing Checklist

✅ Shell startup
✅ Basic commands (pwd, cd, ls, echo)
✅ Custom commands (calc, count, search)
✅ Piping (ls | grep .c)
✅ Background jobs (sleep 20 &)
✅ Job control (jobs, fg, bg)
✅ Command history
✅ Process management

## Key Features Implemented

1. **Shell Command Interpreter** - Full interactive shell
2. **Process Execution** - execvp() system calls
3. **Multithreading** - Concurrent command execution
4. **Shared Memory** - History and environment caching
5. **Pipes** - Inter-process communication
6. **I/O Redirection** - File input/output
7. **Job Control** - Background/foreground processes
8. **Custom Commands** - calc, search, count
9. **Memory Management** - Custom allocator
10. **Supervisor** - Background job cleanup

All features tested and working on Linux!
