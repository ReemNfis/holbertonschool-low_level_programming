# Crash Report

Author: Reem Alnufaisi ([ReemNfis](https://github.com/ReemNfis))

`crash_example.c` is stopped by `SIGSEGV` at line 32 every time it runs. In this report I explain the whole path from the code to the invalid memory access. I did not modify the program.

## Methodology

I built the program with the provided `Makefile`:

```
gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g -o crash_example crash_example.c
```

It compiles with no warnings, so the compiler does not catch this bug.

I ran it in three ways: normally in a terminal, normally with the output redirected to a file, and under `valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes`. Then I opened it in `gdb` to see the line and the register values at the moment of the crash, and used `objdump -d -S` to see the exact instruction.

I asked an AI tool why the program crashes and how to fix it. My evaluation is in section 6. The fix in section 7 is only a suggestion, and the code was not changed.

## 1. Description of the Crash

| Run | What I saw | Exit status |
|---|---|---|
| in a terminal | the two lines from lines 27 and 28, then `Segmentation fault` | 139 |
| output redirected (`> out.txt`) | `out.txt` is empty (0 bytes), then `Segmentation fault` | 139 |
| under Valgrind | `Process terminating with default action of signal 11 (SIGSEGV)` | |

The output in the terminal:

```
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
Segmentation fault
```

The exit status is 139, which is 128 + 11, and 11 is the number of `SIGSEGV`. So the program did not return from `main`. The kernel stopped it. The line at line 34 never appears, because the program stops before it.

The empty file surprised me at first. Lines 27 and 28 did run, but when `stdout` goes to a file instead of a terminal, `printf` keeps the text in a buffer and writes it later. The program was killed before that happened, so the text was lost. Valgrind confirms this: it shows `4,096 bytes in 1 blocks are still reachable`, which is the `stdout` buffer allocated by `puts` at line 27 and never released.

Valgrind's report:

```
Invalid write of size 4
   at 0x10928A: main (crash_example.c:32)
 Address 0x0 is not stack'd, malloc'd or (recently) free'd

Process terminating with default action of signal 11 (SIGSEGV)
 Access not within mapped region at address 0x0
   at 0x10928A: main (crash_example.c:32)
```

What `gdb` showed:

```
Program received signal SIGSEGV, Segmentation fault.
0x000055555555528a in main () at crash_example.c:32
32	    nums[0] = 42;
(gdb) p nums
$1 = (int *) 0x0
(gdb) x/i $pc
=> 0x55555555528a <main+85>:	movl   $0x2a,(%rax)
(gdb) info registers rax
rax            0x0                 0
```

The instruction that crashes is `movl $0x2a,(%rax)`. It writes the 4-byte value 42 (`0x2a`) to the address stored in `rax`, and `rax` is `0`.

## 2. Root Cause Analysis

The root cause is that `main` uses the value returned by `allocate_numbers` without checking it. The function returns `NULL` when `n <= 0` (line 10) or when `malloc` fails (line 14), and `main` calls it with `n = 0`.

`n = 0` is what triggers the crash, but it is not the bug. The bug is the missing `NULL` check between lines 30 and 32. Because of it, any `NULL` from this function would crash the program, including a `malloc` failure with a correct `n`.

### Causal chain

| Step | Line | What happens | Memory state |
|---|---|---|---|
| 1 | 24–25 | `nums = NULL`, `n = 0` | `main`'s frame: `nums = 0x0`, `n = 0` |
| 2 | 27–28 | two `printf` calls | the text goes into the `stdout` buffer |
| 3 | 30 → 4 | `allocate_numbers(0)` is called | a new frame: `n = 0` (a copy), `arr = NULL`, `i = 0` |
| 4 | 9–10 | `n <= 0` is true, so it returns `NULL` | `malloc` at line 12 is never called, so no heap block exists |
| 5 | 30 | `nums` receives `NULL` | `nums` is still `0x0`, and the frame of `allocate_numbers` has ended |
| 6 | 32 | `nums[0] = 42`, which is `*(nums + 0) = 42` | a 4-byte write to address `0x0` |
| 7 | | address 0 has no memory mapped, so the CPU raises a fault | the kernel sends `SIGSEGV` |
| 8 | | the program has no handler for this signal, so it is terminated | exit status 139, and lines 34 to 37 never run |

All of this can be found by reading the code. `n` is always `0`, so the condition at line 9 always has the same result, and `NULL` is always address 0. Running the program only confirms it.

## 3. Stack, Heap, or Both

| What | Region | Details |
|---|---|---|
| `nums` (the pointer) | stack, in `main`'s frame | stored at `-0x8(%rbp)`, holds `0x0` |
| `n`, `arr`, `i` of `allocate_numbers` | stack, in its frame | gone after line 10 |
| the array of integers | does not exist | `malloc` was never called; Valgrind counts 1 allocation only, which is the `stdout` buffer |
| the address being written | neither | address 0 is not in any region: Valgrind says `not stack'd, malloc'd or (recently) free'd` |

The stack is involved only because the bad pointer is stored there. The write itself goes to an address that is not stack and not heap. There is no heap problem here: no block was overflowed and no block was freed.

## 4. Why the Memory Access Is Invalid

### In C

The undefined behavior here is a null pointer dereference. In the C standard, using `*` or `[]` on a null pointer is undefined. CERT C rule EXP34-C ("Do not dereference null pointers") is about this exact case. CERT ERR33-C ("Detect and handle standard library errors") is also related: `allocate_numbers` returns `NULL` on failure like `malloc` does, and the caller ignores it.

### In the operating system

A null pointer is address 0. Linux never maps the lowest pages of a program. On my machine `/proc/sys/vm/mmap_min_addr` is `4096`, so nothing can be mapped below that address. This is on purpose: a `NULL` dereference fails immediately, instead of quietly reading or damaging data.

To write to an address, it has to be in a mapped page that allows writing. Address 0 is not in any page, which is what Valgrind means by `Access not within mapped region at address 0x0`. The CPU raises a fault, and the kernel turns it into `SIGSEGV`.

### Why it happens the same way every time

`n` is always `0`, so the program takes the same path in every run. `NULL` is always 0, so it writes to the same address every time, while stack and heap addresses change with ASLR. And page 0 is never mapped, so the result is always the same.

This is different from `aliasing_example`, where the use-after-free gave a different value each run, because the freed block was still mapped. Here the address is not mapped at all, so it never works by luck.

This is true for this build. Undefined behavior has no guarantees, and with optimization the compiler is allowed to generate different code. With the project's flags (no `-O`), the instruction is a direct write to `0x0`.

## 5. Why Line 32 and Not Another Line

- Line 30 does not crash, because storing `NULL` in a pointer is allowed. A null pointer can be stored, compared and passed to functions.
- Line 34 would also dereference `NULL` through `printf`, but the program never gets there.
- Line 36 would not crash even if it ran, because `free(NULL)` does nothing.
- Line 32 is the first line that uses `nums` to access memory, and `gdb` stops exactly there.

## 6. AI Review

I checked the AI's suggestions against the code, Valgrind and `gdb`.

| What the AI said | My verdict | Why |
|---|---|---|
| `allocate_numbers(0)` returns `NULL`, and line 32 dereferences it | correct | `gdb` shows `nums = 0x0` and `rax = 0` at line 32 |
| `malloc(0)` returns `NULL`, which causes the crash | wrong | `malloc` is never called; line 10 returns before line 12 |
| check `nums` for `NULL` after line 30 | correct fix | it also covers a `malloc` failure |
| change `n` to `1` | hides the bug | a `malloc` failure would still crash at line 32 |

## 7. Suggested Fix (Optional, Not Applied)

> This is only a suggestion. The program was not modified for this analysis.

Check the returned value before using it, like the function expects:

```c
	nums = allocate_numbers(n);
	if (nums == NULL)
	{
		fprintf(stderr, "allocate_numbers failed for n=%d\n", n);
		return (1);
	}

	nums[0] = 42;
```

This covers both cases where `allocate_numbers` returns `NULL`: `n <= 0`, and `malloc` failing. Whether `n = 0` should be allowed is a separate decision for the caller. With the check, the program is correct either way.

## Takeaway

1. The segmentation fault is the last step, not the bug. The bug is the missing check between lines 30 and 32. The crash is how the kernel reacts to a write to address 0.
2. The trigger and the bug are not the same thing. `n = 0` triggers the crash, but any `NULL` returned by the function would crash the same way.
3. A crash needs an address that is not mapped, or that cannot be written. Address 0 is never mapped, so this crash always repeats. Freed heap memory is usually still mapped, which is why a use-after-free often does not crash.
4. The cause is the first invalid access. Line 32 crashes before lines 34 and 36 run.
5. An AI suggestion has to match the path the program actually takes. The `malloc(0)` explanation describes code that never runs.
