# C - More malloc, free

This project builds on `malloc` and `free` with functions that handle failure, copy and join strings, and zero out memory.

## Learning objectives

- What `calloc` does and how to rebuild it with `malloc`
- How to terminate a process with `exit` when an allocation fails
- How to avoid overflow when computing an allocation size
- Why every successful `malloc` needs a matching `free`

## Files

| File | Description |
| ---- | ----------- |
| `main.h` | Header file with the prototypes of all functions |
| `0-malloc_checked.c` | `void *malloc_checked(unsigned int b);` allocates memory and exits with status 98 if `malloc` fails |
| `1-string_nconcat.c` | `char *string_nconcat(char *s1, char *s2, unsigned int n);` concatenates `s1` with the first `n` bytes of `s2` |
| `2-calloc.c` | `void *_calloc(unsigned int nmemb, unsigned int size);` allocates zeroed memory for an array |
| `3-array_range.c` | `int *array_range(int min, int max);` creates an array of integers from `min` to `max` |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 main_file.c function_file.c -o output
```

## Memory check

```
valgrind ./output
```
