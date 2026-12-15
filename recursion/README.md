# C - Recursion

This project covers recursion in C: functions that solve a problem by calling themselves on a smaller version of it.

## Learning objectives

- What recursion is and how a recursive function works
- How to write a base case that stops the recursion
- How to use helper functions to carry extra values through the recursion

## Files

| File | Description |
| ---- | ----------- |
| `main.h` | Header file with the prototypes of all functions |
| `_putchar.c` | `int _putchar(char c);` writes a character to stdout |
| `0-puts_recursion.c` | `void _puts_recursion(char *s);` prints a string followed by a new line |
| `1-print_rev_recursion.c` | `void _print_rev_recursion(char *s);` prints a string in reverse |
| `2-strlen_recursion.c` | `int _strlen_recursion(char *s);` returns the length of a string |
| `3-factorial.c` | `int factorial(int n);` returns the factorial of a number |
| `4-pow_recursion.c` | `int _pow_recursion(int x, int y);` returns `x` raised to the power of `y` |
| `5-sqrt_recursion.c` | `int _sqrt_recursion(int n);` returns the natural square root of a number |
| `6-is_prime_number.c` | `int is_prime_number(int n);` returns 1 if a number is prime, otherwise 0 |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 _putchar.c main_file.c function_file.c -o output
```
