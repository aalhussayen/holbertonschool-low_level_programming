# Algorithmic efficiency comparison

## Setup

- Machine: cloud Linux VM (Ubuntu 24.04, kernel 6.18), Intel Xeon @ 2.30GHz, 2 vCPUs
- Compiler: gcc (Ubuntu 13.3.0-6ubuntu2~24.04.1) 13.3.0
- Compile flags: `-Wall -Werror -Wextra -pedantic -std=gnu99` (no `-O` flag, so the default `-O0`)
- Why gnu99: `baseline_loop.c` uses `unsigned long long`, which `-std=gnu89 -pedantic -Werror` rejects, and the source must not be modified

Command:

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu99 comparison_algorithms.c -o comparison_algorithms
./comparison_algorithms
```

The program was run 5 times.

## Raw output (verbatim)

Run 1:

```
Naive algorithm result: 625025000
Naive algorithm time: 1.157296 seconds
Single-pass algorithm result: 25000
Single-pass algorithm time: 0.000030 seconds
```

Run 2:

```
Naive algorithm result: 625025000
Naive algorithm time: 0.731960 seconds
Single-pass algorithm result: 25000
Single-pass algorithm time: 0.000030 seconds
```

Run 3:

```
Naive algorithm result: 625025000
Naive algorithm time: 0.763498 seconds
Single-pass algorithm result: 25000
Single-pass algorithm time: 0.000030 seconds
```

Run 4:

```
Naive algorithm result: 625025000
Naive algorithm time: 0.717092 seconds
Single-pass algorithm result: 25000
Single-pass algorithm time: 0.000030 seconds
```

Run 5:

```
Naive algorithm result: 625025000
Naive algorithm time: 0.982697 seconds
Single-pass algorithm result: 25000
Single-pass algorithm time: 0.000058 seconds
```

## Execution times

| Run | Naive (s) | Single-pass (s) |
| --- | --- | --- |
| 1 | 1.157296 | 0.000030 |
| 2 | 0.731960 | 0.000030 |
| 3 | 0.763498 | 0.000030 |
| 4 | 0.717092 | 0.000030 |
| 5 | 0.982697 | 0.000058 |
| Average | 0.870509 | 0.000036 |

## Relative difference

- Average naive time: 0.870509 s; average single-pass time: 0.0000356 s
- The naive implementation is ~24,000 times slower than the single-pass implementation (0.870509 / 0.0000356 = 24,452, ratio of the averages).
- Both implementations return the expected counts (naive counts each even element repeatedly, single-pass counts each once), so the comparison is about time only.
- Work done: the naive version runs n(n+1)/2 = 1,250,025,000 inner iterations for n = 50,000, the single-pass version runs 50,000.
