# AI Memory Visualizer + Valgrind Tracer

This project analyzes four small C programs that contain memory bugs on purpose. For each one, the analysis explains where the data lives, how long it stays valid, who owns it, and why Valgrind and the kernel react the way they do.

## Learning Objectives

- Describe stack and heap memory: frames, local variables, heap blocks and their lifetimes
- Track pointer aliasing, and know which pointer owns a block and must free it
- Read Valgrind output: leaks, invalid reads and writes, use-after-free
- Explain a segmentation fault step by step, from the code to the invalid access
- Use AI as a starting point, and find and correct its mistakes

## Requirements

- Programs built with the provided `Makefile`: `gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g`
- `aliasing_example.c` does not build on GCC 12 or newer, because `-Wall` includes `-Wuse-after-free` and `-Werror` makes it an error; it builds on GCC 9 (Ubuntu 20.04), and for the analysis it was built with `-Wno-error=use-after-free`
- Only the files in `analysis/` are submitted, and the programs are not modified

## Files

| File | Description | How it works |
|---|---|---|
| [`analysis/memory_maps.md`](./analysis/memory_maps.md) | Task 0: memory maps of `stack_example`, `aliasing_example` and `heap_example` | Tables of each frame and heap block at every key point, with lifetimes and aliases, checked with `gdb`, `objdump` and Valgrind |
| [`analysis/valgrind_analysis.md`](./analysis/valgrind_analysis.md) | Task 1: every Valgrind report explained | Each report is classified, linked to the memory object involved, and traced back to the lifetime or ownership mistake that caused it |
| [`analysis/crash_report.md`](./analysis/crash_report.md) | Task 2: the `crash_example` segmentation fault | The root cause and the full chain from the code to `SIGSEGV`, the category of undefined behavior, and an optional fix |

## Concepts

### Stack frames

Each function call gets a frame on the stack, with its parameters, local variables, saved `rbp` and return address. The frame ends when the function returns. Its bytes are not cleared, but they no longer belong to it, and the next call writes over them. In `stack_example`, each `walk_stack` frame is 48 bytes and the stack grows toward lower addresses.

### Heap ownership

A heap block lives from `malloc` until `free`, no matter which function created it. The owner is the pointer, or the function, responsible for freeing it. In `heap_example`, each `Person` owns its `name` block, so the `name` must be freed before the struct. `person_free_partial` frees only the struct, and `"Alice\0"` (6 bytes) is definitely lost.

### Aliasing and use-after-free

```c
b = a;      /* copies the address, not the data */
free(a);    /* frees the block; a and b do not change */
b[2];       /* use-after-free */
```

After `b = a`, there are two names for the same block. `free(a)` frees the block, and both `a` and `b` become dangling pointers. In `aliasing_example`, lines 42, 44 and 45 read and write this freed block.

### Reading a Valgrind report

```
Invalid read of size 4
   at main (aliasing_example.c:42)
 Address 0x4a7f088 is 8 bytes inside a block of size 20 free'd
```

`Invalid read of size 4` is the access (one `int`), `at` is the line where it happened, and the `Address` line places it in a block. `free'd` means the block was already freed, and `alloc'd` with "bytes after" means the access went past the end of a live block. For a leak, the report shows where the block was allocated, not where the mistake is.

### Segmentation fault

In `crash_example`, `allocate_numbers(0)` returns `NULL`, and line 32 writes 4 bytes to address 0. Linux never maps the first page of a program, so the CPU raises a fault, and the kernel sends `SIGSEGV` (signal 11, exit status 139). This is a null pointer dereference (CERT EXP34-C), and it happens the same way in every run.

### Using AI

Claude was used as a starting point for the maps, the Valgrind reports and the crash. Every claim was checked against the code, Valgrind and `gdb`, and each file has an AI Review section with the mistakes found.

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
