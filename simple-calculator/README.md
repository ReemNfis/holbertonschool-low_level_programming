# Simple Calculator

This project builds an interactive calculator for the terminal, step by step. The current version prints the menu, reads the user's choice and handles quitting; the four operations are added in later tasks.

## Learning Objectives

- How to structure an interactive program around a menu
- How to read numbers from the user with `scanf`, and check that the input is valid
- How to end a program cleanly on a quit choice or at the end of input (EOF)
- How to build a program in small steps, where each step compiles and runs

## Requirements

- Editors: `vi`, `vim`, `emacs`
- Compiled on Ubuntu 20.04 LTS with `gcc -Wall -Werror -Wextra -pedantic -std=gnu89`
- Code follows the Betty style (`betty-style.pl`, `betty-doc.pl`)
- Allowed: the standard library (`printf`, `scanf`)

## Files

| File | Description | How it works |
|---|---|---|
| [`calculator.c`](./calculator.c) | `main`: prints the menu and reads the user's choice | Prints the title and the options `1` to `4` and `0`; reads the choice with `scanf("%d", &choice)`; prints `Bye!` and returns `0` if the input is not a number, if the input ends, or if the choice is `0`; any other choice prints `Not implemented yet.` |

## Concepts

### Reading input with scanf

```c
if (scanf("%d", &choice) != 1)
{
	printf("Bye!\n");
	return (0);
}
```

`scanf` returns the number of values it read successfully. With `"%d"`, it returns `1` when it reads an integer, `0` when the input is not a number (for example `x`), and `EOF` when there is no more input. Checking `!= 1` handles both failure cases at once, so the program never uses `choice` when it has no value.

### Why &choice

`scanf` must write the number into `choice`, so it needs its address. Passing `choice` without `&` would give `scanf` the current value of the variable instead of where to store the new one.

### Menu-driven programs

The program shows the options, reads one choice and acts on it. The quit option is checked first, so the program can end before doing anything else. Each new operation is added as one more case, without changing the code that reads the input.

## Usage

```
gcc -Wall -Werror -Wextra -pedantic -std=gnu89 calculator.c -o calculator
./calculator
Simple Calculator
1) Add
2) Subtract
3) Multiply
4) Divide
0) Quit
Choice: 0
Bye!
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
