# Valgrind analysis

Valgrind 3.22.0, GCC 13.3, glibc 2.39:

    valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./program

Build note: GCC 12+ rejects `aliasing_example.c` with `-Werror=use-after-free`. Built without editing any file:

    make CFLAGS="-Wall -Wextra -Werror -pedantic -std=gnu89 -g -Wno-use-after-free"

| Program | Result |
|---|---|
| stack_example | 0 errors, no leaks |
| heap_example | 1 leak |
| aliasing_example | 3 invalid accesses, no leaks |
| crash_example | 1 invalid write (see crash_report.md) |

No use of uninitialised memory was reported.

## heap_example: 6 bytes definitely lost

`malloc` at `heap_example.c:21`, called from `main` line 51.

- **Object:** Alice's name buffer (`"Alice\0"` = 6 bytes).
- **Type:** leak due to lost ownership.
- **Cause:** the only pointer to the buffer is `alice->name`. `person_free_partial` (line 41) frees the struct but not the name, so that pointer is destroyed with the struct.
- **Why "definitely":** no pointer to the block remains anywhere at exit.
- Bob's name does not leak because line 66 frees it before the struct.

## aliasing_example: three use-after-free errors

All hit the same 20-byte block: allocated at line 12, freed at line 38 through `a`, then accessed through its alias `b`.

| Valgrind message | Line | Code | Offset in freed block |
|---|---|---|---|
| Invalid read of size 4 | 42 | `b[2]` | 8 (2 * sizeof(int)) |
| Invalid write of size 4 | 44 | `b[3] = 1234` | 12 (3 * sizeof(int)) |
| Invalid read of size 4 | 45 | `b[3]` | 12 |

- **Cause:** the block's lifetime ended at line 38. `b` still holds its address, but the program no longer owns that memory. All three are undefined behaviour.
- **Why no leak:** the block was freed exactly once. Using it afterwards is a different bug from not freeing it.
- **Output differs with and without Valgrind:** natively `b[2]` printed a random-looking number that changed each run; under Valgrind it printed 22. glibc 2.39 reuses the start of a small freed chunk for its own free-list data (tcache), and bytes 8-15 hold a random key. Running with `GLIBC_TUNABLES=glibc.malloc.tcache_count=0` prints 22. Valgrind replaces `malloc`/`free` and holds freed blocks back, so the old value survives.
- The write at line 44 also overwrites part of that allocator data, even though the program exits normally.

## AI check

AI use: Claude helped draft this analysis from compiler and Valgrind runs. ChatGPT was then given the four `.c` files and asked for memory maps, Valgrind predictions and crash causes. Its claims were checked against the real output.

**Incorrect:** ChatGPT predicted `0 allocs` and 0 bytes in use at exit for `crash_example`. The real run shows `1 allocs, 0 frees` and 4,096 bytes still reachable.
**Why:** the first `printf` allocates the `stdout` buffer. The crash kills the process before the C library can release it. It is not a leak in our code.

**Incomplete:** it said the value of `b[2]` is undefined and "might appear to be 22", without explaining why the native run prints changing junk while Valgrind prints 22 (the allocator behaviour described above).

**Misleading:** it gave plain `gcc -g -O0` commands and missed that the project's `Makefile` cannot build `aliasing_example.c` on GCC 13.
