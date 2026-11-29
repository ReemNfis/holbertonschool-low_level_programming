# C - More functions, more nested loops

This project gives more practice with functions and nested loops, by checking characters and drawing shapes with `_putchar`.

## Learning Objectives

- What nested loops are and how to use them
- What a function is and how to use it
- The difference between the declaration and the definition of a function
- What a prototype is
- The scope of variables
- The purpose of the `gcc` flags `-Wall -Werror -pedantic -Wextra -std=gnu89`
- What header files are and how to use them with `#include`

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Standard library not allowed; printing with `_putchar` only (task 9 uses `printf`, allowed by the task)
- All prototypes in `main.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard (`#ifndef MAIN_H`) and the prototypes of all the functions |
| [`_putchar.c`](./_putchar.c) | `_putchar`: writes one character to the standard output | Calls `write(1, &c, 1)`; given by the project |
| [`0-isupper.c`](./0-isupper.c) | `_isupper`: checks for an uppercase character | Returns `1` if `c` is between `'A'` and `'Z'` (ASCII 65 to 90), and `0` otherwise |
| [`1-isdigit.c`](./1-isdigit.c) | `_isdigit`: checks for a digit (`0` to `9`) | Returns `1` if `c` is between `'0'` and `'9'` (ASCII 48 to 57), and `0` otherwise |
| [`2-mul.c`](./2-mul.c) | `mul`: multiplies two integers | Returns `a * b`; negative numbers need no extra check |
| [`3-print_numbers.c`](./3-print_numbers.c) | `print_numbers`: prints the numbers `0` to `9`, then a new line | A `char` goes from `'0'` to `'9'` in a `while` loop; `_putchar` is used only twice |
| [`4-print_most_numbers.c`](./4-print_most_numbers.c) | `print_most_numbers`: prints `0` to `9` except `2` and `4`, then a new line | Same loop as `print_numbers`; an `if` with `!=` and `&&` skips `'2'` and `'4'`, while `a++` always runs |
| [`5-more_numbers.c`](./5-more_numbers.c) | `more_numbers`: prints the numbers `0` to `14` ten times | Nested loops: the outer one runs 10 times and the inner one goes 0 to 14; the tens digit (`a / 10`) is printed only if `a > 9`, and the ones digit (`a % 10`) always |
| [`6-print_line.c`](./6-print_line.c) | `print_line`: draws a straight line of `n` underscores, then a new line | `while (i < n)` prints `_`; if `n <= 0` the loop never runs, so only `'\n'` is printed |
| [`7-print_diagonal.c`](./7-print_diagonal.c) | `print_diagonal`: draws a diagonal line of `n` backslashes | Nested loops: line `i` prints `i` spaces, then `'\\'` and `'\n'`; if `n <= 0`, only `'\n'` is printed |
| [`8-print_square.c`](./8-print_square.c) | `print_square`: prints a square of `#` | Nested loops: `size` lines of `size` `#`, each line ending with `'\n'`; if `size <= 0`, only `'\n'` is printed |
| [`9-fizz_buzz.c`](./9-fizz_buzz.c) | Prints `1` to `100`, with `Fizz` for multiples of 3, `Buzz` for multiples of 5 and `FizzBuzz` for both | Checks `i % 3 == 0 && i % 5 == 0` first, then `% 5`, then `% 3`; a space follows every item except `100` |
| [`10-print_triangle.c`](./10-print_triangle.c) | `print_triangle`: prints a right-aligned triangle of `#` | Nested loops: line `i` prints `size - 1 - i` spaces, then `i + 1` `#`, then `'\n'`; if `size <= 0`, only `'\n'` is printed |

## Concepts

### Character checks

A character check compares the ASCII code with a range: `c >= 'A' && c <= 'Z'`. Writing the characters instead of the numbers (65, 90) gives the same result and is easier to read. The function returns `1` for TRUE and `0` for FALSE.

### Drawing shapes with nested loops

```c
for (i = 0; i < size; i++)
{
	for (j = 0; j < size - 1 - i; j++)
		_putchar(' ');
	for (j = 0; j <= i; j++)
		_putchar('#');
	_putchar('\n');
}
```

The outer loop is the line number. The inner loops decide what each line contains, and the count depends on `i`. For the triangle, line `i` has `size - 1 - i` spaces and `i + 1` `#`, so every line has exactly `size` characters.

### Edge cases first

When the size is `0` or negative, the shape functions print only `'\n'`. Sometimes the loop condition already handles it (`while (i < n)` never runs when `n <= 0`), and sometimes an `if` is checked before the loops.

### Order of conditions

In FizzBuzz, the case "multiple of 3 and 5" is checked first. If `% 3` were checked first, `15` would print `Fizz` and never reach `FizzBuzz`. The most specific condition always goes first.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 _putchar.c 10-main.c 10-print_triangle.c -o 10-triangles
./10-triangles
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
