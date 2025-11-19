/*
 * ============================================================================
 * Built-in Command: calc (Calculator)
 * ============================================================================
 * A simple arithmetic calculator supporting:
 *   - Basic operations: +, -, *, /, %
 *   - Parentheses for precedence
 *   - Integer and floating-point arithmetic
 * 
 * Usage: calc <expression>
 * Example: calc 2 + 3 * 4
 * ============================================================================
 */

#include "cashx.h"

/* Forward declarations for recursive descent parser */
static double parse_expression(char **expr);
static double parse_term(char **expr);
static double parse_factor(char **expr);

/* Skip whitespace in expression */
static void skip_whitespace(char **expr) {
    while (**expr == ' ' || **expr == '\t') {
        (*expr)++;
    }
}

/* Parse a number (integer or float) */
static double parse_number(char **expr) {
    skip_whitespace(expr);
    
    char *end;
    double value = strtod(*expr, &end);
    
    if (end == *expr) {
        error_print("calc: expected number");
        return 0.0;
    }
    
    *expr = end;
    return value;
}

/* Parse factor: number or (expression) */
static double parse_factor(char **expr) {
    skip_whitespace(expr);
    
    if (**expr == '(') {
        (*expr)++;  /* Skip '(' */
        double value = parse_expression(expr);
        skip_whitespace(expr);
        
        if (**expr == ')') {
            (*expr)++;  /* Skip ')' */
        } else {
            error_print("calc: missing closing parenthesis");
        }
        
        return value;
    }
    
    return parse_number(expr);
}

/* Parse term: factor (* | / | %) factor */
static double parse_term(char **expr) {
    double value = parse_factor(expr);
    
    while (1) {
        skip_whitespace(expr);
        
        if (**expr == '*') {
            (*expr)++;
            value *= parse_factor(expr);
        } else if (**expr == '/') {
            (*expr)++;
            double divisor = parse_factor(expr);
            if (divisor == 0.0) {
                error_print("calc: division by zero");
                return 0.0;
            }
            value /= divisor;
        } else if (**expr == '%') {
            (*expr)++;
            int divisor = (int)parse_factor(expr);
            if (divisor == 0) {
                error_print("calc: modulo by zero");
                return 0.0;
            }
            value = (int)value % divisor;
        } else {
            break;
        }
    }
    
    return value;
}

/* Parse expression: term (+ | -) term */
static double parse_expression(char **expr) {
    double value = parse_term(expr);
    
    while (1) {
        skip_whitespace(expr);
        
        if (**expr == '+') {
            (*expr)++;
            value += parse_term(expr);
        } else if (**expr == '-') {
            (*expr)++;
            value -= parse_term(expr);
        } else {
            break;
        }
    }
    
    return value;
}

/* Main calc command implementation */
int builtin_calc(char **args, int argc) {
    if (argc < 2) {
        error_print("calc: usage: calc <expression>");
        error_print("calc: example: calc 2 + 3 * 4");
        return 1;
    }
    
    /* Concatenate all arguments into single expression */
    char expression[MAX_INPUT_SIZE] = {0};
    for (int i = 1; i < argc; i++) {
        strcat(expression, args[i]);
        if (i < argc - 1) {
            strcat(expression, " ");
        }
    }
    
    /* Parse and evaluate */
    char *expr_ptr = expression;
    double result = parse_expression(&expr_ptr);
    
    /* Check if entire expression was consumed */
    skip_whitespace(&expr_ptr);
    if (*expr_ptr != '\0') {
        error_print("calc: unexpected character: '%c'", *expr_ptr);
        return 1;
    }
    
    /* Print result */
    if (result == (int)result) {
        printf("%d\n", (int)result);
    } else {
        printf("%.6f\n", result);
    }
    
    return 0;
}
