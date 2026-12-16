# C - Function pointers

This project covers function pointers in C: storing the address of a function in a variable, passing it to other functions, and calling it later.

## Learning objectives

- What a function pointer is and how to declare one
- How to pass a function as an argument to another function
- How to pick a function at run time from an array of function pointers

## Files

| File | Description |
| ---- | ----------- |
| `function_pointers.h` | Header file with the prototypes for tasks 0 to 2 |
| `0-print_name.c` | `void print_name(char *name, void (*f)(char *));` prints a name using a given function |
| `1-array_iterator.c` | `void array_iterator(int *array, size_t size, void (*action)(int));` runs a function on each element of an array |
| `2-int_index.c` | `int int_index(int *array, int size, int (*cmp)(int));` returns the index of the first element that matches |
| `3-calc.h` | Header file with the `op_t` struct and the prototypes for the calculator |
| `3-op_functions.c` | The five operator functions: `op_add`, `op_sub`, `op_mul`, `op_div`, `op_mod` |
| `3-get_op_func.c` | `int (*get_op_func(char *s))(int, int);` returns the function that matches an operator |
| `3-main.c` | The `calc` program: `calc num1 operator num2` |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 main_file.c function_file.c -o output
```

The calculator:

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 3-main.c 3-op_functions.c 3-get_op_func.c -o calc
```
