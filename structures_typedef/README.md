# C - Structures, typedef

This project covers structures and `typedef` in C: grouping related values into one type, and giving types shorter names.

## Learning objectives

- What a `struct` is and how to use it
- How to access members with `.` and `->`
- What `typedef` is and how to use it
- Why a struct that holds strings needs its own copies of them, and how to free them

## Files

| File | Description |
| ---- | ----------- |
| `dog.h` | Defines `struct dog`, the `dog_t` type, and the function prototypes |
| `1-init_dog.c` | `void init_dog(struct dog *d, char *name, float age, char *owner);` initializes a `struct dog` |
| `2-print_dog.c` | `void print_dog(struct dog *d);` prints a `struct dog` |
| `4-new_dog.c` | `dog_t *new_dog(char *name, float age, char *owner);` creates a new dog with copies of `name` and `owner` |
| `5-free_dog.c` | `void free_dog(dog_t *d);` frees a dog created by `new_dog` |

## Compilation

```
gcc -Wall -pedantic -Werror -Wextra -std=gnu89 main_file.c function_file.c -o output
```

## Memory check

```
valgrind ./output
```
