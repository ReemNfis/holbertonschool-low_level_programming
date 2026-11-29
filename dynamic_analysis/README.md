# Dynamic Analysis & Reverse Logic with GDB

This project covers understanding a C program by watching it run under GDB, instead of guessing its behavior from the source code. The program is [`source.c`](https://github.com/hbtn-edu/public_resources/blob/main/3776-dynamic_analysis/source.c): it reads a number from standard input and prints `OK` or `NO`.

## Learning Objectives

- What dynamic analysis is, and why reading the source is not always enough
- How to use GDB to:
  - run a program under controlled execution
  - set breakpoints, including conditional ones
  - step through code (`next`, `step`, `finish`)
  - inspect variables and function arguments
  - observe control flow decisions
- How to use Visual Studio Code as a frontend on top of GDB
- How to infer an algorithm from runtime behavior

## Requirements

- `source.c` must not be modified
- No print statements or logging added to the program
- Every value must come from runtime inspection, and must be reproducible by repeating the same steps

## Files

| File | Description | How it works |
|---|---|---|
| [`gdb_fundamentals.txt`](./gdb_fundamentals.txt) | Three 32-bit values read from `source.c` at runtime, with the input `123456` | Line 1: `x` in `derive_key` right after the tag loop (breakpoint on line 81). Line 2: `x` just before `derive_key` returns (breakpoint on line 86). Line 3: `acc` in `compute_target` at the end of iteration `i == 0` (conditional breakpoint on line 103, then `next`) |
| [`gdb_vsc.txt`](./gdb_vsc.txt) | Two 32-bit and two 16-bit values read in `validate` with the VS Code debugger, with the input `123456` | Line 1: `tgt` right after `compute_target` returns (breakpoint on line 115, the `if`). Line 2: `tgt` after the branch (breakpoint on line 122, before `mask`); `tgt` is odd, so the `else` branch adds `k ^ 0x00C0FFEE`. Lines 3-4: `mask` and `sig` just before the return (breakpoint on line 125) |

## Concepts

### Static vs dynamic analysis

Static analysis reads the code. Dynamic analysis runs it and watches the values. When a decision depends on values computed at runtime, only dynamic analysis shows the real path the program takes.

### Debug build

```text
gcc -g -O0 source.c -o crackme
```

`-g` adds debug information (line numbers and variable names). `-O0` turns off optimization, so variables are not `<optimized out>` and lines run in order.

### Breakpoints and stepping

A breakpoint stops the program before the line runs. The line GDB shows is the next one to execute.

| Command | Action |
|---|---|
| `break N` / `break func` | stop at line `N` or at the start of `func` |
| `break N if cond` | stop only when `cond` is true |
| `next` | run the line, without entering function calls |
| `step` | run the line, entering function calls |
| `finish` | run until the current function returns, and print its return value |
| `continue` | run until the next breakpoint |

### Inspecting state

| Command | Action |
|---|---|
| `print/x var` | value in hex (`/d` decimal, `/t` binary) |
| `printf "0x%08X\n", var` | 8 uppercase hex digits with leading zeros |
| `info args` / `info locals` | parameters / local variables of the current function |
| `display var` | print `var` after every step |
| `bt` | call stack |
| `watch var` | stop each time `var` changes |

### VS Code

VS Code runs GDB underneath (`"type": "cppdbg"`, `"MIMode": "gdb"` in `launch.json`). F9 sets a breakpoint, F10 is `next`, F11 is `step`, Shift+F11 is `finish`, and `-exec` in the Debug Console sends any GDB command.

## Usage

### VS Code (`gdb_vsc.txt`)

`.vscode/launch.json`:

```json
{
	"version": "0.2.0",
	"configurations": [
		{
			"name": "Debug crackme",
			"type": "cppdbg",
			"request": "launch",
			"program": "${workspaceFolder}/crackme",
			"args": ["<", "${workspaceFolder}/input.txt"],
			"stopAtEntry": false,
			"cwd": "${workspaceFolder}",
			"MIMode": "gdb"
		}
	]
}
```

Set breakpoints (F9) on lines 115, 122 and 125, start with F5, read `tgt`, `mask` and `sig` in the Variables panel, and format them in the Debug Console with `-exec printf "0x%08X\n", tgt` and `-exec printf "0x%04X\n", mask`.

### GDB (`gdb_fundamentals.txt`)

```text
$ gcc -g -O0 source.c -o crackme
$ echo 123456 > input.txt
$ gdb ./crackme
(gdb) break 81
(gdb) break 86
(gdb) break 103 if i == 0
(gdb) run < input.txt
(gdb) printf "0x%08X\n", x
(gdb) continue
(gdb) printf "0x%08X\n", x
(gdb) continue
(gdb) next
(gdb) printf "0x%08X\n", acc
```
