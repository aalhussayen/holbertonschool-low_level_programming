# C - Variadic functions

This project covers variadic functions in C: functions that take a variable number of arguments, using `stdarg.h`.

## Learning objectives

- What variadic functions are and how to use them
- How to use `va_start`, `va_arg` and `va_end`
- Why a variadic function needs a way to know how many arguments it got

## Files

| File | Description |
| ---- | ----------- |
| `variadic_functions.h` | Header file with the prototypes of all functions |
| `0-sum_them_all.c` | `int sum_them_all(const unsigned int n, ...);` returns the sum of all its parameters |
| `1-print_numbers.c` | `void print_numbers(const char *separator, const unsigned int n, ...);` prints numbers, followed by a new line |
| `2-print_strings.c` | `void print_strings(const char *separator, const unsigned int n, ...);` prints strings, followed by a new line |
| `3-print_all.c` | `void print_all(const char * const format, ...);` prints anything, based on a format string |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 main_file.c function_file.c -o output
```
