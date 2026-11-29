# C - Pointers, arrays and strings

This project covers pointers, arrays and strings in C, and rewrites the standard string and memory functions by hand.

## Learning Objectives

- What a pointer is and how to use it
- What an array is, and how pointers and arrays are related
- What a string is and how to work with it
- The scope of variables
- How to pass the address of a variable to a function so the function can change it

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Standard library not allowed; printing with `_putchar` only, unless a task says otherwise
- All prototypes in `main.h`
- `100-atoi.c` is also tested with `-fsanitize=signed-integer-overflow`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard and the prototypes of all the functions |
| [`_putchar.c`](./_putchar.c) | `_putchar`: writes one character to the standard output | Calls `write(1, &c, 1)`; given by the project |
| [`0-reset_to_98.c`](./0-reset_to_98.c) | `reset_to_98`: sets the integer a pointer points to, to 98 | Writes through the pointer with `*n = 98`, so the caller's variable changes |
| [`0-memset.c`](./0-memset.c) | `_memset`: fills memory with a constant byte | Writes `b` into the first `n` bytes at `s`, then returns `s` |
| [`0-strcat.c`](./0-strcat.c) | `_strcat`: concatenates two strings | Walks to the `'\0'` of `dest`, copies `src` from there including its `'\0'`, and returns `dest` |
| [`1-swap.c`](./1-swap.c) | `swap_int`: swaps the values of two integers | Saves `*a` in a temporary variable, then writes through both pointers |
| [`1-memcpy.c`](./1-memcpy.c) | `_memcpy`: copies a memory area | Copies `n` bytes from `src` to `dest`, and returns `dest` |
| [`1-strncat.c`](./1-strncat.c) | `_strncat`: concatenates at most `n` bytes of `src` | Starts at the `'\0'` of `dest`, appends at most `n` bytes, then adds `'\0'` |
| [`2-strlen.c`](./2-strlen.c) | `_strlen`: returns the length of a string | Counts characters until `'\0'`, which is not counted |
| [`2-strchr.c`](./2-strchr.c) | `_strchr`: locates a character in a string | Returns a pointer to the first `c` in `s`, or `NULL`; searching for `'\0'` returns a pointer to the terminator |
| [`2-strncpy.c`](./2-strncpy.c) | `_strncpy`: copies at most `n` bytes of a string | Fills the rest with `'\0'` if `src` is shorter than `n`; adds no `'\0'` if `src` is `n` bytes or longer |
| [`3-puts.c`](./3-puts.c) | `_puts`: prints a string, followed by a new line | Walks the string and prints each character with `_putchar` |
| [`3-strcmp.c`](./3-strcmp.c) | `_strcmp`: compares two strings | Compares byte by byte and returns the difference of the first pair that differs, or `0` |
| [`3-strspn.c`](./3-strspn.c) | `_strspn`: length of the first part of `s` made only of bytes from `accept` | Counts from the start of `s` and stops at the first byte that is not in `accept` |
| [`4-print_rev.c`](./4-print_rev.c) | `print_rev`: prints a string in reverse | Finds the length first, then prints from the last character back to the first |
| [`4-rev_array.c`](./4-rev_array.c) | `reverse_array`: reverses an array of integers in place | Swaps the first and last elements and moves both indexes toward the middle |
| [`4-strpbrk.c`](./4-strpbrk.c) | `_strpbrk`: searches a string for any byte of a set | Returns a pointer to the first byte of `s` that is also in `accept`, or `NULL` |
| [`5-rev_string.c`](./5-rev_string.c) | `rev_string`: reverses a string in place | The same two-index swap as `reverse_array`, on characters |
| [`5-string_toupper.c`](./5-string_toupper.c) | `string_toupper`: changes all lowercase letters to uppercase | Subtracts 32, the ASCII gap between the two cases, from every `'a'` to `'z'` |
| [`5-strstr.c`](./5-strstr.c) | `_strstr`: locates a substring | Returns a pointer to the first occurrence of `needle` in `haystack`; an empty `needle` returns `haystack` |
| [`6-puts2.c`](./6-puts2.c) | `puts2`: prints every other character of a string | Moves the index by two at each step |
| [`6-cap_string.c`](./6-cap_string.c) | `cap_string`: capitalizes every word of a string | A word starts after a space, tab, new line or one of `, ; . ! ? " ( ) { }`; its first letter is changed to uppercase |
| [`7-puts_half.c`](./7-puts_half.c) | `puts_half`: prints the second half of a string | Starts at `len / 2` for even lengths, and at `(len - 1) / 2 + 1` for odd lengths |
| [`7-leet.c`](./7-leet.c) | `leet`: encodes a string into 1337 | Replaces `a` with `4`, `e` with `3`, `o` with `0`, `t` with `7` and `l` with `1` (both cases) using a lookup table, with one `if` and no ternary operator |
| [`7-print_chessboard.c`](./7-print_chessboard.c) | `print_chessboard`: prints an 8x8 board | Prints each of the 8 rows character by character, followed by a new line |
| [`8-print_array.c`](./8-print_array.c) | `print_array`: prints `n` elements of an array of integers | Elements are separated by `, ` and followed by a new line |
| [`8-print_diagsums.c`](./8-print_diagsums.c) | `print_diagsums`: prints the sums of the two diagonals of a square matrix | The matrix is stored row by row, so element (i, j) is `a[i * size + j]`; both diagonals are summed and printed separated by `, ` |
| [`9-strcpy.c`](./9-strcpy.c) | `_strcpy`: copies a string into a buffer | Copies every character including `'\0'`, and returns `dest` |
| [`100-atoi.c`](./100-atoi.c) | `_atoi`: converts a string to an integer | Skips characters before the first digit, counts every `-` to decide the sign, and builds the number digit by digit |

## Concepts

### Pointers

```c
int n;
int *p;

p = &n;      /* p holds the address of n */
*p = 98;     /* writes 98 into n          */
```

A pointer is a variable that holds an address. `&` gives the address of a variable, and `*` reaches the value at that address. A function that receives `&n` can change `n` itself, because it has its address and not a copy of its value.

### Arrays and pointers

```c
int a[5];

a[i]         /* is the same as */
*(a + i)
```

The name of an array gives the address of its first element. `a + i` moves `i` elements, not `i` bytes, because the pointer type gives the size of one element. That is why `a[i]` and `*(a + i)` are the same thing.

### Strings

```c
char s[] = "Hi";    /* 'H' 'i' '\0': 3 bytes */
char *t = "Hi";     /* pointer to a read-only string */
```

A string is an array of characters that ends with `'\0'`. Every string function stops when it reaches `'\0'`, so it is not counted in the length but must always be copied. A string written between quotes is stored in read-only memory, so it can be read through `t` but not modified.

### Memory functions vs string functions

`_memset` and `_memcpy` work on exactly `n` bytes and do not care about `'\0'`. The string functions (`_strcpy`, `_strcat`, `_strcmp` ...) stop at `'\0'`. `_strncpy` is between the two: it stops at `n`, and it may leave the result without `'\0'`.

### Two-index swap

```c
i = 0;
j = len - 1;
while (i < j)
{
	swap(a[i], a[j]);
	i++;
	j--;
}
```

To reverse in place, one index starts at the beginning and one at the end, and they swap and move toward each other. The loop stops in the middle, so every element is moved only once.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 _putchar.c 9-main.c 9-strcpy.c -o 9-strcpy
./9-strcpy
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
