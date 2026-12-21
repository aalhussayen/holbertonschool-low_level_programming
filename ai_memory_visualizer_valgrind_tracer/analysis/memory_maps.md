# Memory maps

Verified with GCC 13.3, glibc 2.39, x86-64, `-g` (no optimisation). Addresses change between runs; the relationships do not.

## 1. stack_example.c (stack only)

The program never calls `malloc`. (Valgrind shows 1 heap block: the `stdout` buffer, owned by the C library.)

At the deepest point, `walk_stack(3, 3)` calling `dump_frame` (stack grows downward):

    higher addresses
    main
    walk_stack   depth=0  max_depth=3  marker=0
    walk_stack   depth=1  max_depth=3  marker=10
    walk_stack   depth=2  max_depth=3  marker=20
    walk_stack   depth=3  max_depth=3  marker=30
    dump_frame   label, depth=3, local_int=103, local_buf="D", p_local -> local_int (same frame)
    lower addresses

| Event | Stack effect |
|---|---|
| `walk_stack(d)` entered | New frame with its own `depth`, `max_depth`, `marker` |
| `dump_frame("enter", d)` | New frame; `p_local` aliases `local_int` |
| `dump_frame` returns | `local_int`, `local_buf`, `p_local` all die |
| `walk_stack(d + 1)` | Can reuse the stack bytes `dump_frame` just released |
| `dump_frame("exit", d)` | A **new** call, so new objects, re-initialised |
| `walk_stack(d)` returns | `marker`, `depth`, `max_depth` die |

Lifetimes:
- `marker` at depth `d` lives from that call's entry to its return, including all deeper recursive calls. That is why it is unchanged at "exit".
- `local_int` and `local_buf` live only during one `dump_frame` call. "enter" and "exit" print the same address at the same depth, but they are different objects in a reused slot.
- `label` points to a string literal (static storage, neither stack nor heap).
- `p_local` never escapes `dump_frame`, so it never dangles.

## 2. aliasing_example.c

| Line | Stack | Heap block H (20 bytes) |
|---|---|---|
| 24-26 | `a=NULL`, `b=NULL`, `n=5` | none |
| 12 (in `make_numbers`) | frame with `n`, `i`, `arr -> H` | allocated, contents indeterminate |
| 16-17 | `i` runs 0..4 | `{0, 11, 22, 33, 44}` |
| 30 | `make_numbers` frame gone, `a -> H` | alive, owned by `main` through `a` |
| 34 | `a -> H`, `b -> H` (aliases) | alive, one block, one owner |
| 38 `free(a)` | `a` and `b` both dangling | **lifetime ended** |
| 42 | read through `b` | use-after-free read |
| 44-45 | write then read through `b` | use-after-free write and read |

- `arr` (a stack variable) dies on return. H does not, because it is on the heap.
- `b = a` copies the address, not the block. There is nothing extra to free: `free(b)` after `free(a)` would be a double free.
- `free(a)` does not set `a` or `b` to `NULL`. Even printing `b` (line 40) uses an indeterminate value in the C standard.

## 3. heap_example.c

After lines 51-52 (`p` and `name` inside `person_new` die on return, the blocks do not):

    STACK (main)        HEAP
    alice  -------->  P1 {name -> N1, age=30}     N1 "Alice\0" (6 bytes)
    bob    -------->  P2 {name -> N2, age=41}     N2 "Bob\0"   (4 bytes)

`main` owns P1 and P2. Each struct owns its name.

| Line | Action | Result |
|---|---|---|
| 66 | `free(bob->name)` | N2 freed |
| 67 | `free(bob)` | P2 freed; `bob` dangles (not used again) |
| 69 | `person_free_partial(alice)` | P1 freed, N1 **not** freed |
| 71 | return | N1 has no pointer to it: leaked |

Parameter `name` in `person_new` points to a string literal, which is copied into the heap block; the literal is never freed.

## AI check

AI use: Claude helped draft this analysis from compiler and Valgrind runs. ChatGPT was then given the four `.c` files and asked for memory maps, Valgrind predictions and crash causes. Its claims were checked against the real output.

**Incorrect:** ChatGPT predicted `0 allocs, 0 frees, 0 bytes allocated` for `stack_example`. Valgrind shows `1 allocs, 1 frees, 4,096 bytes allocated`.
**Why:** it assumed that no `malloc` in our source means no heap use. `printf` allocates a `stdout` buffer inside the C library (here freed at exit). For the same reason its `heap_example` total of `4 allocs, 3 frees` is really `5 allocs, 4 frees`.
**Correction:** "stack only" describes the program's own objects, not the whole process.

**Incomplete:** its maps never say that `dump_frame`'s "enter" and "exit" locals at one depth are different objects, or that the next `walk_stack` reuses the released stack bytes. I added both (section 1), since a matching address can look like a surviving variable.
