# C - Variadic functions

This project covers variadic functions in C: functions like `printf` that accept a variable number of arguments, read one by one with the macros of `<stdarg.h>`.

## Learning Objectives

- What variadic functions are
- How to use the `va_start`, `va_arg` and `va_end` macros
- Why and how to use the `const` type qualifier

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed functions: `write`, `printf`, `putchar`, `exit`, `free`, `malloc`, and the `stdarg.h` macros
- All prototypes in `variadic_functions.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`variadic_functions.h`](./variadic_functions.h) | Header file | Include guard and the prototypes of all the functions |
| [`0-sum_them_all.c`](./0-sum_them_all.c) | `sum_them_all`: returns the sum of all its parameters | `n` gives the number of arguments; the loop reads `n` values with `va_arg(ap, int)` and adds them; returns `0` if `n` is `0` |
| [`1-print_numbers.c`](./1-print_numbers.c) | `print_numbers`: prints numbers, separated by a separator, then a new line | Reads `n` integers; prints the separator after each one except the last, and never if `separator` is `NULL` |
| [`2-print_strings.c`](./2-print_strings.c) | `print_strings`: prints strings, separated by a separator, then a new line | Same loop as `print_numbers` with `va_arg(ap, char *)`; a `NULL` string is printed as `(nil)` |
| [`3-print_all.c`](./3-print_all.c) | `print_all`: prints anything, following a format string, then a new line | A `switch` on each character of `format`: `c` char, `i` integer, `f` float, `s` string (`(nil)` if `NULL`); other characters are ignored; `sep` starts as `""` and becomes `", "` after the first printed value |

## Concepts

### Variadic functions

```c
int sum_them_all(const unsigned int n, ...);
```

`...` means the function accepts any number of extra arguments, of any type. There must be at least one named parameter before it. The function itself cannot know how many arguments were passed or what their types are, so the named parameter gives that information: a count (`n`) or a format string (`format`).

### stdarg.h macros

```c
#include <stdarg.h>

va_list ap;

va_start(ap, n);           /* start after the last named parameter */
x = va_arg(ap, int);       /* read the next argument as an int     */
va_end(ap);                /* finish                               */
```

| Macro | Role |
|---|---|
| `va_list` | the type of the variable that walks through the arguments |
| `va_start(ap, last)` | prepares `ap` to read the arguments after the named parameter `last` |
| `va_arg(ap, type)` | returns the next argument as `type`, and moves `ap` to the one after it |
| `va_end(ap)` | ends the reading; every `va_start` needs one `va_end` |

### Default promotions

In the variadic part, a `char` is passed as an `int`, and a `float` as a `double`. This is why `print_all` reads a character with `va_arg(ap, int)` and a float with `va_arg(ap, double)`. Reading `char` or `float` with `va_arg` is undefined behavior.

### const

```c
const char *separator;            /* the characters cannot be changed      */
const char * const format;        /* the characters and the pointer cannot */
```

`const` tells the compiler that a value must not be changed, and any attempt to change it is a compile error. `const char *` protects the characters the pointer points to. `char * const` protects the pointer itself. `const char * const` protects both, which is why `print_all` reads `format` with an index instead of moving the pointer.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 3-main.c 3-print_all.c -o c
./c
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
