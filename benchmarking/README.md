# Benchmarking and Green Efficiency

This project measures the CPU time of C programs with `clock()`, and compares two algorithms that solve the same problem at very different costs.

## Learning Objectives

- How to measure CPU time with `clock()` from `<time.h>`
- Why CPU time is different from wall-clock time
- Why several runs of the same code give different times
- How algorithmic complexity appears in the measured time
- How to place timing boundaries so that printing is never measured

## Requirements

- Compiled on Ubuntu (WSL) with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-long-long`
- Times are CPU time, averaged over three consecutive runs
- All `printf` calls come after the last `clock()` reading

## Files

| File | Description | How it works |
|---|---|---|
| [`baseline_loop.c`](./baseline_loop.c) | Times a fixed loop of 100,000,000 iterations | `clock()` is read before and after the loop; the accumulator is `volatile`, so the compiler cannot remove the loop |
| [`comparison_algorithms.c`](./comparison_algorithms.c) | Compares a naive and an efficient way to count even numbers in an array of 50,000 elements | One version uses nested loops, the other one pass; both are timed on the same data |
| [`instrumentation_lab.c`](./instrumentation_lab.c) | Times several phases of one program separately | Builds a pseudo-random dataset with a fixed seed, processes it and checks it with a checksum; each phase has its own `start` and `end`, and `TOTAL` covers all of them |
| [`baseline_loop-metrics.md`](./baseline_loop-metrics.md) | Raw times of the baseline loop | Three runs copied exactly, with their average |
| [`comparison_algorithms-metrics.md`](./comparison_algorithms-metrics.md) | Raw times of the two counting algorithms | Three runs per algorithm, with their averages |
| [`green_efficiency_analysis.md`](./green_efficiency_analysis.md) | Written analysis of all the measurements | Methodology, observed differences, the link with energy, limitations and the takeaway |

## Concepts

### clock()

```c
#include <time.h>

clock_t start;
clock_t end;
double seconds;

start = clock();
/* code to measure */
end = clock();
seconds = (double)(end - start) / CLOCKS_PER_SEC;
```

`clock()` returns the CPU time used by the program, in clock ticks. The difference between two readings, divided by `CLOCKS_PER_SEC`, gives the seconds spent between them. The cast to `double` is needed, otherwise the division is done on integers and the decimals are lost.

### CPU time vs wall-clock time

CPU time counts only the time the processor spent running the program. Wall-clock time is the real time that passed, including the time the program waited for input, the disk or other programs. A program that sleeps for 5 seconds has a wall-clock time of 5 seconds and a CPU time close to 0.

### Why runs are different

The same deterministic code gives different times because of the state of the machine: other programs running, the CPU frequency, and the cache. The first run often starts with a cold cache and is slower. This is why the times are measured several times and averaged.

### volatile

```c
volatile unsigned long long result;
```

`volatile` tells the compiler that the variable may change in ways it cannot see, so every read and write must really happen. Without it, an optimizing compiler could see that the loop result is never used and remove the loop, and the measured time would be close to zero. The type is `unsigned long long`, which C89 does not have, so `-Wno-long-long` stops `-pedantic` from rejecting it.

### Complexity

An O(n) algorithm does work proportional to `n`. An O(n²) algorithm does work proportional to `n * n`, so doubling `n` multiplies its time by four. For 50,000 elements, this is the difference between 50,000 checks and more than one billion.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -Wno-long-long comparison_algorithms.c -o comparison_algorithms
./comparison_algorithms
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
