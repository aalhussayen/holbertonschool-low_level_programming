# Green Efficiency Analysis

## Measurement Methodology

All three programs were compiled with `gcc -Wall -Werror -Wextra -pedantic -std=gnu99` (default `-O0`) and run on one cloud Linux VM (Intel Xeon @ 2.30GHz, 2 vCPUs, gcc 13.3.0). The `-std=gnu99` choice was forced: `baseline_loop.c` uses `unsigned long long`, which `-std=gnu89 -pedantic -Werror` rejects, and the provided source was not modified. Time was measured with `clock()` and converted with `CLOCKS_PER_SEC`, so every number is CPU time, not wall-clock time. `baseline_loop` ran 3 times, `comparison_algorithms` 5 times and `instrumentation_lab` 5 times.

In `instrumentation_lab.c`, TOTAL starts before the first phase and ends after the last one, and each phase is timed around its own function call only. Because the intervals are nested, TOTAL cannot be smaller than a phase. That held in all 5 runs, and the three phases summed to within 3 microseconds of TOTAL each time, which is the cost of the extra `clock()` calls.

## Observed Performance Differences

The baseline loop (100,000,000 iterations) took 0.200714, 0.199299 and 0.197072 seconds, a mean of 0.199028 s and a spread of 0.003642 s (1.8%).

In the comparison program the naive algorithm averaged 0.870509 s and the single-pass algorithm 0.0000356 s, so the naive version was about 24,000 times slower (0.870509 / 0.0000356 = 24,452). This matches the work done: for n = 50,000 the naive version runs n(n+1)/2 = 1,250,025,000 inner iterations and the single pass runs 50,000, a 25,000-fold difference.

Cost per iteration differs between loops: about 1.99 ns for the baseline (0.199028 s / 100,000,000) against about 0.70 ns for the naive inner loop (0.870509 s / 1,250,025,000). Iteration counts therefore predict relative cost only within the same loop.

In the instrumented program the means were TOTAL 0.000416 s, BUILD_DATA 0.000172 s, PROCESS 0.000169 s and REDUCE 0.0000736 s. Build and process cost about the same, and reduce cost less than half of either.

## Relation Between Runtime and Energy Consumption

No energy or power was measured in this experiment, so no energy value is reported. The measured quantity is CPU time. If a busy core draws roughly the same power whichever code it runs, which is an assumption not tested here, CPU energy scales with CPU time. Under that assumption the naive version would use about 24,000 times the CPU energy of the single-pass version for the same task. The runtime gap (0.870509 s against 0.0000356 s) is measured evidence; the energy gap is only inferred from it. Runtime also says nothing about memory, I/O or idle power, none of which were measured.

## Limitations of the Experiment

- Only one machine was used, and it is a shared cloud VM. The naive times ranged from 0.717092 s to 1.157296 s, a spread of 0.440204 s or about 51% of the mean, while the baseline spread was only 1.8%. Averages over 5 runs therefore carry real uncertainty.
- `CLOCKS_PER_SEC` is 1,000,000 here, so the resolution is 1 microsecond. The single-pass time of 0.000030 s is only 30 ticks, and the instrumented phases (0.000064 to 0.000261 s) are tens to hundreds of ticks, so ratios between them are rough.
- The first instrumented run was slower (TOTAL 0.000575 s) than runs 3 to 5 (0.000330 to 0.000350 s). These data do not show why.
- Only `-O0` builds were measured; optimized builds were not tested.
- `clock()` measures CPU time, so waiting time is not counted.

## Practical Engineering Takeaway

The largest gain measured came from the algorithm, not from tuning: replacing the quadratic loop with a single pass reduced 0.870509 s to 0.0000356 s for the same input. Before optimizing, instrument the phases, as `instrumentation_lab` does, to see where time goes; there build and process dominate reduce. Repeat the runs and report averages with their spread, because single runs varied by up to 51% on this machine. Less CPU time is the measurable step toward less energy, subject to the assumption stated above.
