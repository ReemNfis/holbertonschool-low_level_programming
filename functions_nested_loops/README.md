# C - Functions, nested loops

This project covers writing functions, using nested loops and putting prototypes in a header file. All printing is done with `_putchar`.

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
- Standard library not allowed; printing with `_putchar` only (task 11 uses `printf`, allowed by the task)
- All prototypes in `main.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard (`#ifndef MAIN_H`) and the prototypes of all the functions, included with `#include "main.h"` |
| [`_putchar.c`](./_putchar.c) | `_putchar`: writes one character to the standard output | Calls `write(1, &c, 1)`; given by the project and compiled with every task that prints |
| [`0-putchar.c`](./0-putchar.c) | Prints `_putchar`, followed by a new line | Calls `_putchar` once for each character, then `_putchar('\n')` |
| [`1-alphabet.c`](./1-alphabet.c) | `print_alphabet`: prints the lowercase alphabet, then a new line | A `char` goes from `'a'` to `'z'` in a `while` loop; `_putchar` is used only twice, once in the loop and once for `'\n'` |
| [`2-print_alphabet_x10.c`](./2-print_alphabet_x10.c) | `print_alphabet_x10`: prints the lowercase alphabet 10 times | Nested loops: the outer `int` counter runs 10 times, and the inner `char` loop starts again at `'a'` each time and ends with `'\n'` |
| [`3-islower.c`](./3-islower.c) | `_islower`: checks for a lowercase character | Returns `1` if `c` is between `'a'` and `'z'` (ASCII 97 to 122), and `0` otherwise |
| [`4-isalpha.c`](./4-isalpha.c) | `_isalpha`: checks for an alphabetic character | Returns `1` if `c` is in `'a'` to `'z'` or `'A'` to `'Z'` (two ranges joined with `\|\|`), and `0` otherwise |
| [`5-sign.c`](./5-sign.c) | `print_sign`: prints the sign of a number | Prints `+` and returns `1` if positive, prints `0` and returns `0` if zero, prints `-` and returns `-1` if negative |
| [`6-abs.c`](./6-abs.c) | `_abs`: computes the absolute value of an integer | Returns `-n` if `n` is negative, and `n` otherwise |
| [`7-print_last_digit.c`](./7-print_last_digit.c) | `print_last_digit`: prints and returns the last digit of a number | Takes `n % 10` first, then makes the digit positive, which stays safe for `INT_MIN`; prints it with `'0' + digit` and returns it |
| [`8-24_hours.c`](./8-24_hours.c) | `jack_bauer`: prints every minute of the day, from `00:00` to `23:59` | Nested loops: hours 0 to 23 outside and minutes 0 to 59 inside; each number is split into tens (`/ 10`) and ones (`% 10`) |
| [`9-times_table.c`](./9-times_table.c) | `times_table`: prints the 9 times table, starting with 0 | Nested loops over rows and columns 0 to 9; after the first column, each product is preceded by `, `, plus one extra space when it has one digit, so the columns line up |
| [`10-add.c`](./10-add.c) | `add`: adds two integers and returns the result | Returns `a + b` |
| [`11-print_to_98.c`](./11-print_to_98.c) | `print_to_98`: prints all integers from `n` to `98`, then a new line | Counts up if `n <= 98` and down otherwise; prints `, ` after every number except `98` |

## Concepts

### Declaration, definition and prototype

```c
int add(int a, int b);           /* declaration (prototype) */

int add(int a, int b)            /* definition */
{
	return (a + b);
}
```

The declaration tells the compiler the name of the function, its parameters and its return type. The definition contains the body. A prototype is a declaration that also lists the parameter types, so the compiler can check every call before it sees the definition.

### Header files

```c
#ifndef MAIN_H
#define MAIN_H

int _putchar(char c);
int add(int a, int b);

#endif
```

The header holds the prototypes, and every `.c` file includes it with `#include "main.h"`. The quotes mean the file is searched in the project folder first, while `< >` is for system headers. The include guard (`#ifndef` ... `#endif`) makes sure the content is added only once, even if the header is included twice.

### Scope

A variable declared inside a function exists only inside that function, from its declaration until the closing `}`. Two functions can use the same name `i` without affecting each other.

### Nested loops

```c
for (row = 0; row < rows; row++)
{
	for (col = 0; col < cols; col++)
		print(row, col);
	_putchar('\n');
}
```

The inner loop runs completely for each iteration of the outer loop, so the body runs `rows * cols` times. This is how the tables, the 24 hours and the repeated alphabets are printed.

### Printing digits with _putchar

`_putchar` prints one character, so a number is printed digit by digit. For a number from 0 to 99, `n / 10` gives the tens digit and `n % 10` gives the ones digit, and each one is printed with `'0' + digit`.

### The compiler flags

| Flag | Meaning |
|---|---|
| `-Wall` | enables the main warnings |
| `-Wextra` | enables extra warnings, such as unused parameters |
| `-Werror` | turns every warning into an error, so the build stops |
| `-pedantic` | rejects anything outside standard C |
| `-std=gnu89` | uses the C89 standard with GNU extensions: variables at the top of a block, comments with `/* */` |

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 _putchar.c 1-main.c 1-alphabet.c -o 1-alphabet
./1-alphabet
abcdefghijklmnopqrstuvwxyz
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
