/*
 * ============================================================================
 * Built-in Command: count (File Statistics)
 * ============================================================================
 * Counts lines, words, and characters in a file (similar to wc command)
 * 
 * Usage: count [-l] [-w] [-c] <filename>
 * Options:
 *   -l : count lines only
 *   -w : count words only
 *   -c : count characters only
 *   (no flags: show all statistics)
 * ============================================================================
 */

#include "cashx.h"

int builtin_count(char **args, int argc) {
    if (argc < 2) {
        error_print("count: usage: count [-l] [-w] [-c] <filename>");
        error_print("count: -l (lines), -w (words), -c (characters)");
        return 1;
    }
    
    int show_lines = 0;
    int show_words = 0;
    int show_chars = 0;
    char *filename = NULL;
    
    /* Parse arguments */
    for (int i = 1; i < argc; i++) {
        if (strcmp(args[i], "-l") == 0) {
            show_lines = 1;
        } else if (strcmp(args[i], "-w") == 0) {
            show_words = 1;
        } else if (strcmp(args[i], "-c") == 0) {
            show_chars = 1;
        } else {
            filename = args[i];
        }
    }
    
    /* If no flags specified, show all */
    if (!show_lines && !show_words && !show_chars) {
        show_lines = show_words = show_chars = 1;
    }
    
    if (!filename) {
        error_print("count: no filename specified");
        return 1;
    }
    
    /* Open file */
    FILE *file = fopen(filename, "r");
    if (!file) {
        error_print("count: %s: %s", filename, strerror(errno));
        return 1;
    }
    
    /* Count statistics */
    long line_count = 0;
    long word_count = 0;
    long char_count = 0;
    
    int in_word = 0;
    int c;
    
    while ((c = fgetc(file)) != EOF) {
        char_count++;
        
        if (c == '\n') {
            line_count++;
        }
        
        if (isspace(c)) {
            in_word = 0;
        } else {
            if (!in_word) {
                word_count++;
                in_word = 1;
            }
        }
    }
    
    fclose(file);
    
    /* Display results */
    if (show_lines) {
        printf("Lines: %ld\n", line_count);
    }
    if (show_words) {
        printf("Words: %ld\n", word_count);
    }
    if (show_chars) {
        printf("Characters: %ld\n", char_count);
    }
    
    return 0;
}
