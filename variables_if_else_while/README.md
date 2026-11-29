# C - Variables, if, else, while

This project covers variables, operators, conditions and the `while` loop in C, and how characters are stored as ASCII codes.

## Learning Objectives

- Arithmetic, relational and logical operators
- Which values are TRUE and FALSE in C
- How to use `if` and `if ... else`
- How to declare and assign `char`, `int` and `unsigned int` variables
- How to print variables with `printf`
- How to use the `while` loop
- What the ASCII character set is
- The purpose of the `gcc` flags `-m32` and `-m64`

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- `system` is not allowed
- All files end with a new line

## Files

| File | Description | How it works |
|---|---|---|
| [`0-positive_or_negative.c`](./0-positive_or_negative.c) | Prints whether a random number is positive, negative or zero | `if` / `else if` / `else` compares `n` with `0`, then `printf("%d is ...\n", n)` prints the number and its sign |
| [`1-last_digit.c`](./1-last_digit.c) | Prints the last digit of a random number and compares it to 5 and 0 | `n % 10` gives the last digit (negative when `n` is negative), then `if` / `else if` / `else` chooses the message |
| [`2-print_alphabet.c`](./2-print_alphabet.c) | Prints the lowercase alphabet, followed by a new line | A `char` starts at `'a'`, and a `while` loop prints it with `putchar` and increments it until `'z'`; this works because letters have consecutive ASCII codes |
| [`3-print_alphabets.c`](./3-print_alphabets.c) | Prints the alphabet in lowercase, then in uppercase, followed by a new line | Two `while` loops reuse one `char`: `'a'` to `'z'`, then `'A'` to `'Z'`, and one `putchar('\n')` at the end |
| [`4-print_alphabt.c`](./4-print_alphabt.c) | Prints the lowercase alphabet except `q` and `e` | A `while` loop from `'a'` to `'z'`; `if (letter == 'e' \|\| letter == 'q')` skips the two letters |
| [`5-print_numbers.c`](./5-print_numbers.c) | Prints all single digit numbers of base 10, starting from `0` | An `int` counter goes from `0` to `9`, and `putchar(number + '0')` turns each digit into its character |
| [`6-print_numberz.c`](./6-print_numberz.c) | Prints all single digit numbers with `putchar` only and no `char` variable | An `int` counter from `0` to `9`, converted to a character with `number + '0'` |
| [`7-print_tebahpla.c`](./7-print_tebahpla.c) | Prints the lowercase alphabet in reverse | A `char` starts at `'z'`, and the loop runs while `letter >= 'a'` with `letter--` |
| [`8-print_base16.c`](./8-print_base16.c) | Prints all the numbers of base 16 in lowercase | Two loops over two ASCII ranges: `'0'` to `'9'`, then `'a'` to `'f'`, then one `putchar('\n')` |
| [`9-print_comb.c`](./9-print_comb.c) | Prints all single digit numbers separated by `, ` | An `int` counter from `0` to `9`; the digit is printed every time, and `, ` only when `number != 9` |

## Concepts

### TRUE and FALSE

C has no boolean type in C89. Any condition that gives `0` is FALSE, and any other value is TRUE. A comparison such as `n > 0` gives `1` when it is true and `0` when it is false.

### Operators

| Type | Operators | Example |
|---|---|---|
| Arithmetic | `+ - * / %` | `n % 10` gives the remainder of the division by 10, which is the last digit |
| Relational | `== != < > <= >=` | `n == 0` |
| Logical | `&& \|\| !` | `c >= 'a' && c <= 'z'` |

### if and while

```c
if (condition)
	statement;
else if (condition2)
	statement;
else
	statement;

init;
while (condition)
{
	body;
	update;
}
```

`if` runs its block once when the condition is TRUE. `while` checks its condition before every iteration, so it can run zero times. The update must change something in the condition, otherwise the loop never ends.

### ASCII

Every character is stored as a number. `'0'` to `'9'` are 48 to 57, `'A'` to `'Z'` are 65 to 90, and `'a'` to `'z'` are 97 to 122. Because the digits are consecutive, a digit `n` becomes its character with `n + '0'`, and a character `c` becomes its digit with `c - '0'`.

### -m32 and -m64

`-m32` compiles for a 32-bit system, and `-m64` for a 64-bit system. The size of some types, such as `long` and pointers, changes between the two (4 bytes on 32-bit, 8 bytes on 64-bit).

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 2-print_alphabet.c -o 2-print_alphabet
./2-print_alphabet
abcdefghijklmnopqrstuvwxyz
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
