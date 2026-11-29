# C - Hello, World

This project covers the first steps in C: how a source file becomes an executable through the four stages of `gcc`, and how to print text and type sizes.

## Learning Objectives

- What happens when you type `gcc main.c`
- What `main` is and why it is the entry point of a program
- How to print with `printf`, `puts` and `putchar`
- How to get the size of a type with `sizeof`
- How to compile with `gcc`, and what the default output `a.out` is
- How to check code style with `betty`

## Requirements

- Editors: `vi`, `vim`, `emacs`
- C files compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- Shell scripts are exactly 2 lines, and the first line is `#!/bin/bash`
- The shell scripts read the C file name from the variable `$CFILE`
- All files end with a new line

## Files

| File | Description | How it works |
|---|---|---|
| [`0-preprocessor`](./0-preprocessor) | Runs a C file through the preprocessor only | `gcc -E $CFILE -o c`: `-E` stops after preprocessing, and `-o c` saves the result in a file named `c` |
| [`1-compiler`](./1-compiler) | Compiles a C file without linking | `gcc -c $CFILE`: stops after the assembler and creates `name.o` |
| [`2-assembler`](./2-assembler) | Generates the assembly code of a C file | `gcc -S $CFILE`: stops after compilation and creates `name.s` |
| [`3-name`](./3-name) | Compiles a C file into an executable named `cisfun` | `gcc $CFILE -o cisfun`: runs all four stages, and `-o` replaces the default name `a.out` |
| [`4-puts.c`](./4-puts.c) | Prints a sentence using `puts` | `puts` prints the string and adds `\n` by itself; `\"` prints a literal `"` |
| [`5-printf.c`](./5-printf.c) | Prints a sentence using `printf` | `printf` does not add a new line, so the string ends with `\n` |
| [`6-size.c`](./6-size.c) | Prints the size in bytes of several C types | `sizeof` gives the size of each type; every value is cast to `unsigned long` and printed with `%lu`, so the code stays warning-free under the project flags |

## Concepts

### The four stages of compilation

```
main.c -> Preprocessor -> Compiler -> Assembler -> Linker -> a.out
```

- **Preprocessor:** handles every line that starts with `#`. It pastes the content of `#include` files, replaces `#define` macros and removes comments. The output is still C code.
- **Compiler:** translates the preprocessed C code into assembly code for the processor.
- **Assembler:** translates the assembly code into machine code, in an object file (`.o`).
- **Linker:** joins the object files with the libraries they use (for example, the code of `printf`) and produces the executable.

### gcc options

| Option | Stops after | Output |
|---|---|---|
| `-E` | the preprocessor | preprocessed C code, printed or saved with `-o` |
| `-S` | the compiler | `file.s` (assembly) |
| `-c` | the assembler | `file.o` (object file, not linked) |
| `-o name` | does not stop | sets the name of the output file |

### Printing functions

```c
#include <stdio.h>
int puts(const char *s);
int printf(const char *format, ...);
```

`puts` prints a string and adds a new line at the end. `printf` prints formatted text, where `%d`, `%c`, `%s` and `%lu` are replaced by the values that follow the format, and it adds nothing at the end.

### sizeof

```c
sizeof(type)
```

`sizeof` is an operator, not a function. The compiler calculates it and gives the number of bytes a type uses on the machine it compiles for. Its result has the type `size_t`, which is why it is printed with `%lu` after a cast to `unsigned long`.

## Usage

```
export CFILE=main.c
./0-preprocessor
./3-name
./cisfun

gcc -Wall -Werror -Wextra -pedantic -std=gnu89 6-size.c -o size
./size
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
