# Crash report: crash_example.c

## Description
The program receives SIGSEGV at line 32, `nums[0] = 42;`. Valgrind: invalid write of size 4 at address `0x0`.

## Root cause
`main` uses the result of `allocate_numbers` without checking it for `NULL`.

## Causal chain
1. Line 25: `n = 0`.
2. Line 30: `allocate_numbers(0)` is called.
3. Lines 9-10: `n <= 0` is true, so it returns `NULL`. `malloc` is never called.
4. Line 30: `nums` receives `NULL`.
5. Line 32: `nums[0]` means `*(nums + 0)`, a 4-byte write to address 0.
6. Address 0 is not mapped in the process, so the CPU faults and the kernel sends SIGSEGV. Lines 34-36 never run.

## Why the access is invalid
`NULL` points to no object. Dereferencing it is undefined behaviour (**null pointer dereference**); the segfault is how it shows up on this system.

## Stack or heap?
Neither is accessed. `nums` itself is a stack variable in `main`, but the target, address 0, is not part of the stack or any heap block. No array was ever allocated, so this is not a use-after-free or an overflow. (The 4096 bytes Valgrind lists as "still reachable" are the `stdout` buffer, not this program's data.)

## Suggested fix (not applied)
    nums = allocate_numbers(n);
    if (!nums)
        return (1);

Changing only `n` to a positive value would hide the missing check: `malloc` can still return `NULL`.

## AI check

AI use: Claude helped draft this analysis from compiler and Valgrind runs. ChatGPT was then given the four `.c` files and asked for memory maps, Valgrind predictions and crash causes. Its claims were checked against the real output.

**Correct:** `n = 0` makes `allocate_numbers` return `NULL` without calling `malloc`, and line 32 writes through it. A `NULL` check prevents the crash.

**Speculative:** it listed uninitialised pointer, use-after-free, buffer overflow and stack overflow as possible causes. These are general causes of segfaults; none occurs here (`nums` is explicitly `NULL` and no block exists).

**Incorrect:** its "complete corrected program" declares `int i` inside `for (...)`. With this project's `-std=gnu89` it does not compile: `'for' loop initial declarations are only allowed in C99 or C11 mode`. The declaration must be at the top of the function.

**Incorrect:** its predicted heap summary (`0 allocs`) misses the 4,096-byte `stdout` buffer.
