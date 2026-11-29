# C - Function pointers

This project covers function pointers in C: storing the address of a function in a variable, and passing it to another function that calls it (a callback).

## Learning Objectives

- What function pointers are and how to use them
- What a function pointer exactly holds
- Where a function pointer points to in the virtual memory

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed functions: `malloc`, `free`, `exit`, `_putchar` (task 3: the standard library)
- Prototypes in `function_pointers.h` (tasks 0 to 2) and `3-calc.h` (task 3)

## Files

| File | Description | How it works |
|---|---|---|
| [`function_pointers.h`](./function_pointers.h) | Header file for tasks 0 to 2 | Include guard, `<stddef.h>` for `size_t`, and the prototypes |
| [`0-print_name.c`](./0-print_name.c) | `print_name`: prints a name using a given function | Calls `f(name)`; does nothing if `name` or `f` is `NULL` |
| [`1-array_iterator.c`](./1-array_iterator.c) | `array_iterator`: runs a function on each element of an array | Loops over the array and calls `action` on each element; does nothing if `array` or `action` is `NULL` |
| [`2-int_index.c`](./2-int_index.c) | `int_index`: searches for an integer in an array | Returns the index of the first element for which `cmp` does not return `0`; returns `-1` if no element matches, if `size <= 0`, or if `array` or `cmp` is `NULL` |
| [`3-calc.h`](./3-calc.h) | Header file for the calculator | Include guard, the `op_t` struct (an operator string and a function pointer) and the prototypes |
| [`3-op_functions.c`](./3-op_functions.c) | `op_add`, `op_sub`, `op_mul`, `op_div`, `op_mod`: the five operations | Each one returns the result of one operation on `a` and `b` |
| [`3-get_op_func.c`](./3-get_op_func.c) | `get_op_func`: selects the function that matches an operator | Walks the `ops` table until the `{NULL, NULL}` entry, and returns the matching `f`, or `NULL` |
| [`3-main.c`](./3-main.c) | `main`: runs `calc num1 operator num2` | Converts the numbers with `atoi` and calls the function returned by `get_op_func`; prints `Error` and exits with `98` (wrong number of arguments), `99` (unknown operator) or `100` (division or modulo by `0`) |

## Concepts

### What a function pointer holds

A function is a block of machine code in memory, in the text (code) segment of the program. Its name gives the address of its first instruction. A function pointer is a variable that stores that address, so the function can be called through the variable.

### Declaring and calling

```c
return_type (*name)(parameter_types);

void (*f)(char *);
f = print_upper;      /* the name of a function is its address */
f("Reem");            /* calls print_upper("Reem") */
```

The parentheses around `*name` are required. Without them, `void *f(char *);` would declare a function that returns `void *`, not a pointer to a function.

### Callbacks

```c
void array_iterator(int *array, size_t size, void (*action)(int));
```

A function that receives a function pointer does not need to know what the work is. `array_iterator` only walks the array, and the caller decides what happens to each element by passing a different `action`. The same loop can print, double or check the values.

### A table of functions

```c
op_t ops[] = {
	{"+", op_add},
	{"-", op_sub},
	{"*", op_mul},
	{"/", op_div},
	{"%", op_mod},
	{NULL, NULL}
};
```

Each entry joins an operator with the function that performs it. `get_op_func` compares the operator with each entry until it finds a match or reaches `{NULL, NULL}`, which marks the end. Adding a new operation means adding one line to the table, without a new `if`.

### Reading a function that returns a function pointer

```c
int (*get_op_func(char *s))(int, int);
```

Read it from the name outward: `get_op_func` is a function that takes a `char *`, and returns a pointer to a function that takes `(int, int)` and returns `int`.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 3-main.c 3-op_functions.c 3-get_op_func.c -o calc
./calc 1024 '*' 98
100352
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
