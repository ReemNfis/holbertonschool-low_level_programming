# C - malloc, free

This project covers dynamic memory allocation in C: asking for memory at runtime with `malloc`, giving it back with `free`, and checking for leaks with `valgrind`.

## Learning Objectives

- The difference between automatic and dynamic allocation
- What `malloc` and `free` are and how to use them
- Why and when to use `malloc`
- How to use `valgrind` to check for memory leaks

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed functions: `malloc`, `free`, `_putchar`
- All prototypes in `main.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard and the prototypes of all the functions |
| [`0-create_array.c`](./0-create_array.c) | `create_array`: creates an array of chars and fills it with a given char | Returns `NULL` if `size` is `0`; allocates `size` bytes, fills each one with `c` and returns the array; it is not a string, so no `'\0'` is added |
| [`1-strdup.c`](./1-strdup.c) | `_strdup`: returns a newly allocated copy of a string | Returns `NULL` if `str` is `NULL`; counts the length, allocates `len + 1` bytes, copies every character and adds `'\0'` |
| [`2-str_concat.c`](./2-str_concat.c) | `str_concat`: concatenates two strings into new memory | A `NULL` string is treated as `""`; allocates `len1 + len2 + 1` bytes, copies `s1` then `s2` after it, and adds one `'\0'`; returns `NULL` only if `malloc` fails |
| [`3-alloc_grid.c`](./3-alloc_grid.c) | `alloc_grid`: returns a 2D array of integers, all set to `0` | Returns `NULL` if `width` or `height` is `0` or negative; allocates an array of `height` row pointers, then one row of `width` integers for each; if a row fails, frees the rows already allocated and the array, then returns `NULL` |
| [`4-free_grid.c`](./4-free_grid.c) | `free_grid`: frees a 2D grid created by `alloc_grid` | Frees every row first, then the array of row pointers; `height` is needed because the pointer does not say how many rows there are |

## Concepts

### Automatic vs dynamic allocation

| | Automatic | Dynamic |
|---|---|---|
| Who allocates | the program, when the function starts | you, with `malloc` |
| Who frees | the program, when the function returns | you, with `free` |
| Size | fixed when the code is written | any size, decided at runtime |
| Where | stack | heap |
| Lives until | the function returns | `free` is called |

A local variable disappears when its function returns, and its size must be known at compile time. `malloc` is needed when the size is known only at runtime, when the data must live after the function returns, or when the data is too big for the stack (8 MB by default).

### malloc

```c
#include <stdlib.h>
void *malloc(size_t size);
```

`malloc` allocates `size` contiguous bytes on the heap and returns the address of the first one. It returns `void *`, an address without a type, which is converted automatically when stored in a typed pointer. The memory is not initialized, so it contains garbage until it is written. When there is no memory available, `malloc` returns `NULL`, so the result is always checked before it is used.

```c
p = malloc(count * sizeof(int));
if (p == NULL)
	return (NULL);
```

The size is always written as `count * sizeof(type)`, because `malloc` counts bytes and not elements.

### free

```c
void free(void *ptr);
```

`free` gives a block back, using the same address `malloc` returned. It does not change the pointer, so the pointer still holds the old address and must not be used again. Each `malloc` must have exactly one `free`. Forgetting it is a memory leak, calling it twice is a double free, and using the memory after it is a use-after-free.

### Two levels: a grid

```c
grid = malloc(height * sizeof(int *));
for (i = 0; i < height; i++)
	grid[i] = malloc(width * sizeof(int));
```

A grid is an array of addresses, where each address points to one row. `grid[i][j]` first takes the address of row `i`, then element `j` in that row. Freeing happens in the opposite order: the rows first, then the array. Freeing the array first would lose the addresses of the rows.

### valgrind

```
valgrind --leak-check=full ./program
```

`valgrind` runs the program and watches every allocation and every memory access. A clean program ends with `All heap blocks were freed -- no leaks are possible` and `ERROR SUMMARY: 0 errors`. Compiling with `-g` adds line numbers, so each problem points to the line where it happened.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 -g 3-main.c 3-alloc_grid.c 4-free_grid.c -o grid
valgrind --leak-check=full ./grid
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
