# AI Memory Visualizer + Valgrind Tracer

This project analyzes four small C programs that contain memory bugs on purpose. For each one I explain where the data lives, how long it stays valid, who owns it, and why Valgrind and the kernel react the way they do.

## Learning Objectives

- Describe stack and heap memory: frames, local variables, heap blocks and their lifetimes
- Track pointer aliasing and know which pointer owns a block and must free it
- Read Valgrind output: leaks, invalid reads and writes, use-after-free
- Explain a segmentation fault step by step, from the code to the invalid access
- Use AI as a starting point, and find and correct its mistakes

## Requirements

- Programs built with the provided `Makefile`: `gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g`
- `aliasing_example.c` does not build on GCC 12 or newer, because `-Wall` includes `-Wuse-after-free` and `-Werror` makes it an error. It builds on GCC 9 (Ubuntu 20.04). For the analysis I built it with `-Wno-error=use-after-free`
- Only the files in `analysis/` are submitted, and the programs are not modified

## Files

| File | Task | Description |
|---|---|---|
| [`analysis/memory_maps.md`](./analysis/memory_maps.md) | 0 - AI Memory Visualizer | Stack and heap maps of `stack_example`, `aliasing_example` and `heap_example`, with the lifetime of each object and the pointers that share memory |
| [`analysis/valgrind_analysis.md`](./analysis/valgrind_analysis.md) | 1 - Valgrind & AI Memory Tracer | Each Valgrind report, its type, the memory object it involves, and the misuse that caused it |
| [`analysis/crash_report.md`](./analysis/crash_report.md) | 2 - AI Assisted Crash Report | The root cause of the `crash_example` segmentation fault and the full chain from the code to the crash |

## Main Findings

| Program | Finding |
|---|---|
| `stack_example` | each `walk_stack` frame is 48 bytes and the stack grows down; a frame ends at `return` and its memory is reused by the next call |
| `aliasing_example` | `b = a` copies the address only; after `free(a)` both `a` and `b` are dangling, and lines 42, 44 and 45 are use-after-free |
| `heap_example` | `person_free_partial` frees the struct but not its `name`, so `"Alice\0"` (6 bytes) is definitely lost |
| `crash_example` | `allocate_numbers(0)` returns `NULL`, and line 32 writes 4 bytes to address 0, which is never mapped, so the kernel sends `SIGSEGV` |

## AI Usage

I used Claude for the first version of the memory maps, the first reading of the Valgrind reports, and a list of possible causes and fixes for the crash. I checked everything it said against the code, the normal program output, Valgrind, `gdb` and `objdump`, and kept only what the evidence confirmed. Each file has an AI Review section with the mistakes I found and why they were wrong.

## Usage

```
cd programs
make
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes -s ./heap_example
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes -s ./aliasing_example
./crash_example; echo $?
```

## Author

Reem Alnufaisi - [GitHub](https://github.com/ReemNfis)
