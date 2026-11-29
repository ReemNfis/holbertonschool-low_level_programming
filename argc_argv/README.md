# C - argc, argv

This project covers how a C program receives the words typed on the command line, and how to compile functions that do not use all their parameters.

## Learning Objectives

- How to use the arguments passed to a program
- The two prototypes of `main`, and when to use each one
- How to use `__attribute__((unused))` or `(void)` to compile functions with unused variables or parameters

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- No global variables, no more than 5 functions per file
- Allowed: the standard library
- All prototypes in `main.h`

## Files

| File | Description | How it works |
|---|---|---|
| [`main.h`](./main.h) | Header file | Include guard and the prototype of `_putchar` |
| [`0-whatsmyname.c`](./0-whatsmyname.c) | Prints the name of the program | Prints `argv[0]` as it was typed, so a renamed program prints its new name; `argc` is marked unused |
| [`1-args.c`](./1-args.c) | Prints the number of arguments passed to the program | Prints `argc - 1`, because `argc` also counts the program name; `argv` is marked unused |
| [`2-args.c`](./2-args.c) | Prints all the arguments it receives, one per line | Loops over `argv` from index `0` to `argc - 1`, so the program name is printed first |
| [`3-mul.c`](./3-mul.c) | Multiplies two numbers and prints the result | Converts `argv[1]` and `argv[2]` with `atoi`; prints `Error` and returns `1` when `argc` is not `3` |
| [`4-add.c`](./4-add.c) | Adds positive numbers and prints the result | Checks that every character of each argument is a digit, then adds it with `atoi`; prints `0` with no arguments, and `Error` (returns `1`) on a non-digit |

## Concepts

### The two prototypes of main

```c
int main(void);
int main(int argc, char *argv[]);
```

The first form is used when the program takes nothing from the command line. The second gives the program its arguments. `argc` (argument count) is the number of words, including the program name. `argv` (argument vector) is an array of strings with those words: `argv[0]` is the program name, and `argv[argc]` is `NULL`.

```
./mul 10 98
argc = 3
argv[0] = "./mul"   argv[1] = "10"   argv[2] = "98"   argv[3] = NULL
```

### Arguments are strings

Every argument arrives as text, even a number. `"98"` is the characters `'9'`, `'8'`, `'\0'`, so it must be converted with `atoi` before any calculation. `atoi` stops at the first non-digit, so `4-add.c` checks each character first to reject an input like `"1a"`.

### Unused parameters

```c
int main(int argc __attribute__((unused)), char *argv[])

int main(int argc, char *argv[])
{
	(void)argc;
	...
}
```

With `-Wextra`, a parameter that is never used gives a warning, and `-Werror` stops the build. `__attribute__((unused))` is a GCC extension that marks the parameter as unused on purpose. `(void)argc;` does the same in standard C: it uses the value without doing anything with it.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 3-mul.c -o mul
./mul 10 98
980
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
