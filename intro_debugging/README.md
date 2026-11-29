# Debugging Visualization with Python Tutor

This project covers finding and fixing logic errors in C by tracing the program step by step with [Python Tutor's C visualizer](https://pythontutor.com/c.html).

## Learning Objectives

- What debugging is, and why step by step tracing is necessary
- How to use Python Tutor to run C code line by line, inspect variables, follow loops and see how functions are called and return
- How to find and fix common logic errors:
  - off-by-one loop conditions
  - wrong loop control variables
  - wrong variable updates
  - wrong use of function return values

## Requirements

- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Allowed: variables, `if` / `else`, `for` / `while` loops, nested loops, functions
- Not allowed: pointers, arrays, structs, dynamic memory, file I/O
- The output must match exactly, including spaces and new lines
- Function names, file names and `main` must not be changed

## Files

| File | Description | How it works |
|---|---|---|
| [`sum_to_n.c`](./sum_to_n.c) | `sum_to_n`: returns the sum of all integers from `1` to `n` | `sum` starts at `n`, the `for` loop adds every `i` from `1` to `n - 1`, and the function returns `sum` (`sum_to_n(10)` gives `55`). Bugs fixed: the function returned `n` instead of `sum`, and the condition `i < n` never added `n` itself, which is now covered by starting `sum` at `n` |
| [`multiplication_table.c`](./multiplication_table.c) | `print_table`: prints the multiplication table from `1` to `size` | Nested loops: `row` and `col` both run from `1` to `size`, printing `row * col` and a space, then `\n` after each row. Bug fixed: an extra `col++` inside the inner loop increased `col` twice per iteration and skipped every other column |
| [`row_sums.c`](./row_sums.c) | `row_sum` / `total_sum`: sums every product `row * col` of a grid | `row_sum` returns the sum of one row, and `total_sum` stores each row in `current` and adds it to `total` (`total_sum(3, 3)` gives `36`). Bug fixed: `current` was accumulated with `+=`, so each row was counted again for every row after it; `current` now holds only the current row (`=`) |

## Concepts

### Logic errors

A logic error compiles and runs, but gives the wrong result. The compiler cannot find it, because the code is valid C. The only way to find it is to compare what the program does with what it should do, step by step.

### Debugging workflow

1. **Expected vs actual:** write the expected output, run the program and compare.
2. **Predict:** before each step, predict the next value of the variable you suspect.
3. **Trace:** run the code step by step in Python Tutor and watch the variables in the stack frame.
4. **First divergence:** stop at the first step where the real value is different from the prediction. The bug is there or just before it.
5. **Minimal fix:** change only what causes the bug, then compile and trace again.

### Off-by-one

```c
for (i = a; i < b; i++)    /* runs b - a times     */
for (i = a; i <= b; i++)   /* runs b - a + 1 times */
```

The difference between `<` and `<=` is one iteration, and it is the most common loop bug. Checking the first and last value of `i` shows it right away.

### Accumulator

```c
sum = 0;                   /* before the loop */
sum = sum + value;         /* inside the loop */
```

An accumulator must start from its neutral value before the loop, and be updated once per iteration. If it is not reset where it should be, values from earlier iterations are counted again.

### Return values

```c
x = f(x);
printf("%d\n", f(x));
```

A function's result is lost if it is not stored or used. A call like `f(x);` alone runs the function and throws away its result.

### Tools

| Tool | Use |
|---|---|
| [Python Tutor (C)](https://pythontutor.com/c.html) | shows the execution: the green arrow is the line just executed, and the red arrow is the next line |
| `gcc` | the final check: Python Tutor accepts newer C, but the checker compiles with `-std=gnu89` |
| `cat -e` | shows `$` at the end of each line, so extra spaces and missing new lines are visible |

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 sum_to_n.c -o sum_to_n
./sum_to_n | cat -e
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
