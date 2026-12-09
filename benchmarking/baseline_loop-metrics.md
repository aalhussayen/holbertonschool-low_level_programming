# Baseline execution measurement

## Setup

- Machine: cloud Linux VM (Ubuntu 24.04, kernel 6.18), Intel Xeon @ 2.30GHz, 2 vCPUs
- Compiler: gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
- Compile flags: `-Wall -Werror -Wextra -pedantic -std=gnu99` (no `-O` flag, so the default `-O0`)
- Why gnu99: `baseline_loop.c` uses `unsigned long long`, which `-std=gnu89 -pedantic -Werror` rejects, and the source must not be modified

Command:

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu99 baseline_loop.c -o baseline_loop
./baseline_loop
```

## Raw output (verbatim)

Run 1:

```
Iterations: 100000000
Execution time: 0.200714 seconds
```

Run 2:

```
Iterations: 100000000
Execution time: 0.199299 seconds
```

Run 3:

```
Iterations: 100000000
Execution time: 0.197072 seconds
```

## Summary

- Times: 0.200714, 0.199299, 0.197072 seconds
- Mean: 0.199028 seconds
- Spread (max - min): 0.003642 seconds (1.8% of the mean)
- The three runs are close but not identical, as expected for a deterministic computation measured with `clock()` on a shared machine.
