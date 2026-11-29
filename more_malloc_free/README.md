# C - More malloc, free

This project continues dynamic memory allocation in C: ending a program with `exit`, and writing by hand what `calloc` does on top of `malloc`.

## Learning Objectives

- How to use the `exit` function
- What the functions `calloc` and `realloc` from the standard library are, and how to use them

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed functions: `malloc`, `free`, `exit`
- All prototypes in `main.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard and the prototypes of all the functions |
| [`0-malloc_checked.c`](./0-malloc_checked.c) | `malloc_checked`: allocates memory with `malloc` | Returns the pointer if `malloc` succeeds; if it returns `NULL`, `exit(98)` ends the whole program |
| [`1-string_nconcat.c`](./1-string_nconcat.c) | `string_nconcat`: concatenates `s1` and the first `n` bytes of `s2` | A `NULL` string is treated as `""`; if `n` is larger than `s2`, all of `s2` is used; allocates `len1 + n + 1` bytes and ends the result with `'\0'`; returns `NULL` if `malloc` fails |
| [`2-calloc.c`](./2-calloc.c) | `_calloc`: allocates memory for an array and sets it to zero | Returns `NULL` if `nmemb` or `size` is `0`; allocates `nmemb * size` bytes with `malloc` and writes `0` into every byte |
| [`3-array_range.c`](./3-array_range.c) | `array_range`: creates an array of integers from `min` to `max` | Returns `NULL` if `min > max`; allocates `max - min + 1` integers and stores `min + i` at index `i` |

## Concepts

### exit

```c
#include <stdlib.h>
void exit(int status);
```

`exit` ends the whole program immediately, from any function, not only from `main`. `status` is the exit status: `0` means success and any other value means an error. The shell shows it with `echo $?`. In `malloc_checked`, this means the caller never receives `NULL`, so it does not need to check the result.

### return vs exit

`return` ends only the current function and goes back to the caller. `exit` ends the program, wherever it is called. In `main`, `return (98);` and `exit(98);` give the same status.

### calloc

```c
void *calloc(size_t nmemb, size_t size);
```

`calloc` allocates an array of `nmemb` elements of `size` bytes each, and sets every byte to `0`. This is the difference with `malloc`, which leaves garbage in the memory. `_calloc` does the same thing by hand: one `malloc` of `nmemb * size` bytes, then a loop that writes `0` into each byte.

### realloc

```c
void *realloc(void *ptr, size_t size);
```

`realloc` changes the size of a block that was already allocated. It may extend the block where it is, or allocate a new one, copy the old content into it and free the old one. Because the block can move, the result must be stored in a new pointer first: if `realloc` fails it returns `NULL` and the old block is still valid.

```c
tmp = realloc(p, new_size);
if (tmp == NULL)
	return (NULL);
p = tmp;
```

### Treating NULL as an empty string

In `string_nconcat`, a `NULL` input is replaced with `""` at the start. `""` is a real string of length 0, so the rest of the function works without any special case.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 0-main.c 0-malloc_checked.c -o a
./a
echo $?
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
