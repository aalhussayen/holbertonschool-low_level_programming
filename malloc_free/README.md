# C - malloc, free

This project covers dynamic memory allocation in C with `malloc` and `free`.

## Learning objectives

- What `malloc` and `free` are and how to use them
- How to use `valgrind` to find memory leaks and invalid memory use
- Why every successful `malloc` needs a matching `free`

## Files

| File | Description |
| ---- | ----------- |
| `main.h` | Header file with the prototypes of all functions |
| `0-create_array.c` | `char *create_array(unsigned int size, char c);` creates an array of chars and initializes it with a specific char |
| `1-strdup.c` | `char *_strdup(char *str);` returns a pointer to a newly allocated copy of a string |
| `2-str_concat.c` | `char *str_concat(char *s1, char *s2);` concatenates two strings into newly allocated memory |
| `3-alloc_grid.c` | `int **alloc_grid(int width, int height);` returns a 2 dimensional array of integers, all set to 0 |
| `4-free_grid.c` | `void free_grid(int **grid, int height);` frees a grid created by `alloc_grid` |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 main_file.c function_file.c -o output
```

## Memory check

```
valgrind ./output
```
