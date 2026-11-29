# AI Memory Visualizer + Valgrind Tracer

Analysis of four small C programs with deliberate memory bugs: where each object lives, how long it is valid, who owns it, and why Valgrind and the kernel react the way they do. AI output was used as a hypothesis and checked against real evidence.

## Learning Objectives

- Describe stack and heap memory explicitly: frames, locals, heap blocks and their lifetimes
- Track pointer aliasing and decide which pointer owns a block and must free it
- Interpret Valgrind output: leaks, invalid reads and writes, use-after-free
- Explain a segmentation fault as a deterministic chain from code to invalid access
- Use AI critically: find and correct its mistakes

## Files

| File | Task | Content |
|---|---|---|
| [`analysis/memory_maps.md`](./analysis/memory_maps.md) | 0 - AI Memory Visualizer | Step-by-step stack and heap maps of `stack_example`, `aliasing_example` and `heap_example`, with lifetimes and aliases |
| [`analysis/valgrind_analysis.md`](./analysis/valgrind_analysis.md) | 1 - Valgrind & AI Memory Tracer | Every Valgrind report classified and mapped to the memory object and the misuse that caused it |
| [`analysis/crash_report.md`](./analysis/crash_report.md) | 2 - AI Assisted Crash Report | Root cause and full causal chain of the `crash_example` segmentation fault |

## Reviewer Guide

The key point of each review criterion, and where it is shown.

| Criterion | Key point | Where |
|---|---|---|
| Memory model | A frame dies at `return`; a heap block lives from `malloc` to `free`; `main` owns blocks returned to it; a struct owns its `name` block | [memory_maps](./analysis/memory_maps.md): Lifetimes tables in sections 1 to 3 |
| Aliasing | `b = a` copies an address; after `free(a)` both `a` and `b` are dangling | [memory_maps](./analysis/memory_maps.md): section 2 |
| Valgrind | 3 use-after-free reports from one lifetime violation at line 38; the leak is reported at line 21 but caused at line 41 (lost ownership) | [valgrind_analysis](./analysis/valgrind_analysis.md): Summary of Findings |
| Crash | missing `NULL` check → 4-byte write to address 0 → no page mapped → `SIGSEGV` → exit 139 | [crash_report](./analysis/crash_report.md): section 2 |
| Critical AI use | 4 corrections in memory_maps, 3 in valgrind_analysis, 12 cause and fix proposals judged in crash_report, each with evidence | the AI Review section of each file |

## AI Usage

- **Tool:** Claude.
- **How:** the AI produced the first memory maps from the source code alone, the first interpretation of each Valgrind report, and a list of possible causes and fixes for the crash.
- **Verification:** each claim was checked against the code, the program output in normal runs, Valgrind, `gdb` (stack pointer, registers), `objdump` (frame sizes, faulting instruction) and `valgrind --trace-malloc=yes` (allocation sizes).
- **Rule:** an AI statement was kept only when the evidence confirmed it.

## Requirements

- Programs built with the provided `Makefile`: `gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g`
- `aliasing_example.c` fails to build on GCC 12 or newer, because `-Wall` includes `-Wuse-after-free` and `-Werror` makes it an error. It builds on GCC 9 (Ubuntu 20.04). For the analysis it was built with `-Wno-error=use-after-free`
- Only the files in `analysis/` are submitted; the programs are not modified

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
