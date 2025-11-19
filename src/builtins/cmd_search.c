/*
 * ============================================================================
 * Built-in Command: search (Recursive File Search)
 * ============================================================================
 * Recursively searches for files matching a pattern in a directory tree
 * 
 * Usage: search <pattern> [directory]
 * Example: search "*.c" /home/user/project
 * ============================================================================
 */

#include "cashx.h"

/* Helper: Check if filename matches pattern (basic wildcard support) */
static int pattern_match(const char *pattern, const char *str) {
    if (*pattern == '\0' && *str == '\0') {
        return 1;
    }
    
    if (*pattern == '*') {
        /* Try matching rest of pattern with current position or skip char */
        return pattern_match(pattern + 1, str) || 
               (*str != '\0' && pattern_match(pattern, str + 1));
    }
    
    if (*pattern == '?' || *pattern == *str) {
        return pattern_match(pattern + 1, str + 1);
    }
    
    return 0;
}

/* Recursive directory search function */
static void search_directory(const char *dir_path, const char *pattern, int *found_count) {
    DIR *dir = opendir(dir_path);
    if (!dir) {
        return;  /* Skip inaccessible directories */
    }
    
    struct dirent *entry;
    
    while ((entry = readdir(dir)) != NULL) {
        /* Skip . and .. */
        if (strcmp(entry->d_name, ".") == 0 || strcmp(entry->d_name, "..") == 0) {
            continue;
        }
        
        /* Build full path */
        char full_path[MAX_PATH_LEN];
        snprintf(full_path, sizeof(full_path), "%s/%s", dir_path, entry->d_name);
        
        struct stat st;
        if (stat(full_path, &st) == 0) {
            if (S_ISDIR(st.st_mode)) {
                /* Recursively search subdirectory */
                search_directory(full_path, pattern, found_count);
            } else if (S_ISREG(st.st_mode)) {
                /* Check if filename matches pattern */
                if (pattern_match(pattern, entry->d_name)) {
                    printf("%s\n", full_path);
                    (*found_count)++;
                }
            }
        }
    }
    
    closedir(dir);
}

/* Main search command implementation */
int builtin_search(char **args, int argc) {
    if (argc < 2) {
        error_print("search: usage: search <pattern> [directory]");
        error_print("search: example: search \"*.txt\" .");
        return 1;
    }
    
    char *pattern = args[1];
    char *search_dir = (argc >= 3) ? args[2] : ".";
    
    /* Verify directory exists */
    struct stat st;
    if (stat(search_dir, &st) != 0 || !S_ISDIR(st.st_mode)) {
        error_print("search: %s: not a valid directory", search_dir);
        return 1;
    }
    
    printf("Searching for '%s' in '%s'...\n", pattern, search_dir);
    
    int found_count = 0;
    search_directory(search_dir, pattern, &found_count);
    
    printf("\nFound %d matching file(s)\n", found_count);
    
    return 0;
}
