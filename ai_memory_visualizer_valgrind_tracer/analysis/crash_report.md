# Crash Report

Author: Reem Alnufaisi ([ReemNfis](https://github.com/ReemNfis))

`crash_example.c` is terminated by `SIGSEGV` at line 32, every run. This report explains the full chain from the code to the invalid access, without modifying the program.

## Methodology

Built with the provided `Makefile`:

```
gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g -o crash_example crash_example.c
```

- **Build:** compiles with no warning. The compiler does not detect the bug.
- **Runs:** a normal run in a terminal, a normal run with output redirected to a file, then `valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes`.
- **Inspection:** `gdb` for the faulting line and register values, `objdump -d -S` for the faulting instruction.
- **AI:** an AI tool was asked for possible causes and fixes. Section 6 evaluates each proposal.
- **Code:** not modified. The fix in section 7 is a suggestion only.

## 1. Description of the Crash

| Run | Output | Exit status |
|---|---|---|
| In a terminal | the two lines from lines 27 and 28, then `Segmentation fault` | 139 |
| Output redirected (`> out.txt`) | `out.txt` is empty (0 bytes), then `Segmentation fault` | 139 |
| Under Valgrind | `Process terminating with default action of signal 11 (SIGSEGV)` | |

Terminal output:

```
crash_example: deterministic NULL dereference (segmentation fault)
  requesting n=0
Segmentation fault
```

- **Exit status 139** = 128 + 11, and 11 is the number of `SIGSEGV`. The process did not return from `main`; the kernel killed it.
- **Line 34 never prints.** Execution stops before it.
- **Empty file when redirected:** lines 27 and 28 did run, but when `stdout` is not a terminal it is fully buffered. The text was still in the `printf` buffer when the process was killed, so it was never written. Valgrind confirms the buffer was never released: `4,096 bytes in 1 blocks are still reachable`, allocated by `puts` from line 27.

Valgrind:

```
Invalid write of size 4
   at 0x10928A: main (crash_example.c:32)
 Address 0x0 is not stack'd, malloc'd or (recently) free'd

Process terminating with default action of signal 11 (SIGSEGV)
 Access not within mapped region at address 0x0
   at 0x10928A: main (crash_example.c:32)
```

gdb:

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

The faulting instruction is `movl $0x2a,(%rax)`: write the 4-byte value 42 (`0x2a`) to the address in `rax`, and `rax` is `0`.

## 2. Root Cause Analysis

**Root cause:** `main` dereferences the return value of `allocate_numbers` without checking it. The function's contract says it returns `NULL` when `n <= 0` (line 10) or when `malloc` fails (line 14), and `main` calls it with `n = 0`.

`n = 0` is the **trigger**. The **defect** is the missing `NULL` check between lines 30 and 32: with that defect, any `NULL` return crashes, including a `malloc` failure with a valid `n`.

### Causal chain

| Step | Line | What happens | Memory state |
|---|---|---|---|
| 1 | 24–25 | `nums = NULL`, `n = 0` | `main`'s frame: `nums = 0x0`, `n = 0` |
| 2 | 27–28 | two `printf` calls | text goes into the `stdout` buffer |
| 3 | 30 → 4 | `allocate_numbers(0)` is called | new frame: `n = 0` (copy), `arr = NULL`, `i = 0` |
| 4 | 9–10 | `n <= 0` is true, so `return NULL;` | `malloc` on line 12 is **never called**; no heap block exists |
| 5 | 30 | `nums = NULL` | `nums` still `0x0`; the callee's frame is gone |
| 6 | 32 | `nums[0] = 42` means `*(nums + 0) = 42` | a 4-byte **write** to address `0x0` |
| 7 | | the CPU finds no mapping for address 0 and raises a page fault | the kernel sends `SIGSEGV` |
| 8 | | no handler is installed, so the default action terminates the process | exit 139; lines 34 to 37 never run |

Every step follows from the source code alone: `n` is a constant `0`, the condition on line 9 has only one outcome, and `NULL` is always address 0. Running the program only confirms what the code already decides.

## 3. Stack, Heap, or Both

| Element | Region | Detail |
|---|---|---|
| `nums` (the pointer) | **stack**, `main`'s frame | at `-0x8(%rbp)`; holds `0x0` |
| `n`, `arr`, `i` of `allocate_numbers` | **stack**, callee's frame | dead after line 10 |
| the integer array | **does not exist** | `malloc` was skipped; Valgrind counts 1 alloc, the `stdout` buffer only |
| the target of the write | **neither** | address 0 is outside every region: Valgrind says `not stack'd, malloc'd or (recently) free'd` |

The invalid access involves stack memory only as the place where the bad pointer is stored. The access itself targets no memory at all. This is not a heap error: there is no block to overflow and no block that was freed.

## 4. Why the Memory Access Is Invalid

### At the C level

- **Category of undefined behavior:** null pointer dereference. Applying `*` (or `[]`) to a null pointer is undefined in the C standard. CERT C rule **EXP34-C** ("Do not dereference null pointers") covers exactly this case.
- **Contributing rule:** CERT **ERR33-C** ("Detect and handle standard library errors"): `allocate_numbers` forwards `malloc`'s `NULL` convention, and the caller ignores it.

### At the operating system level

- A null pointer is the address `0`. Linux never maps the lowest pages of a process: `/proc/sys/vm/mmap_min_addr` is `4096` here, so no mapping can exist below that address. This is deliberate, so that `NULL` dereferences fail immediately instead of silently reading or corrupting data.
- The write needs a page that is mapped **and** writable. Address 0 has no page at all, which Valgrind words as `Access not within mapped region at address 0x0`.
- With no page, the CPU raises a fault, and the kernel turns it into `SIGSEGV`.

### Why it is deterministic

- `n` is hard-coded to `0`, so the path is the same in every run.
- `NULL` is always 0, so the address is the same in every run, unlike heap or stack addresses, which change with ASLR.
- Page 0 is never mapped, so the result is the same in every run.

The use-after-free in `aliasing_example` gave a different value on every run because the dead block was still mapped. Here the address is unmapped, so there is no "lucky" outcome.

One limit: this is deterministic for this build. Undefined behavior gives no guarantee, and an optimizing compiler would be allowed to transform the code differently. With the project flags (no `-O`), the instruction is a direct write to `0x0`.

## 5. Why the Crash Is at Line 32, Not Elsewhere

- **Not line 30:** assigning `NULL` to `nums` is valid. A null pointer may be stored, compared and passed around.
- **Not line 34:** `printf` would read `nums[0]`, also a null dereference, but execution never gets there.
- **Not line 36:** `free(NULL)` is defined to do nothing, so it would not crash even if reached.
- **Line 32** is the first instruction that uses `nums` to access memory, and gdb stops exactly there.

## 6. AI Review

The AI tool was asked: "Why does this program crash, and how can it be fixed?" Each proposal was checked against the code, Valgrind, and gdb.

### Proposed causes

| AI proposal | Verdict | Reason |
|---|---|---|
| `allocate_numbers(0)` returns `NULL` and line 32 dereferences it | **Correct** | lines 9–10 return `NULL`; gdb shows `nums = 0x0` and `rax = 0` at line 32 |
| `malloc(0)` returns `NULL`, which causes the crash | **Incorrect** | `malloc` is never called: line 10 returns before line 12. Valgrind counts only 1 alloc, the `stdout` buffer |
| `nums[0]` writes past the end of a zero-size heap array | **Incorrect** | no heap block exists; Valgrind says `not ... malloc'd`, not `bytes after a block` |
| the crash is in `printf` on line 34, which reads `nums[0]` | **Incorrect** | the first invalid access is the write on line 32; line 34 is never reached |
| nothing is printed because the program crashes before any output | **Partly incorrect** | lines 27 and 28 run. In a terminal they appear; when redirected they are lost in the unflushed `stdout` buffer |
| `nums` is an uninitialized pointer with a random value | **Incorrect** | `nums` is set to `NULL` on line 24 and again on line 30. Its value is defined, which is exactly why the crash is repeatable |
| stack corruption | **Speculative** | no evidence: no write touches the stack wrongly, Valgrind reports no stack error, and the faulting address is 0 |

### Proposed fixes

| AI proposal | Verdict | Reason |
|---|---|---|
| check `if (nums == NULL)` after line 30 and exit with an error | **Correct** | fixes the defect; also covers `malloc` failure with a valid `n` |
| change `n` to `1` | **Hides the bug** | removes the trigger, not the defect: a `malloc` failure would still crash on line 32 |
| return `malloc(0)` when `n == 0` | **Incorrect** | `malloc(0)` returns either `NULL` or a pointer to 0 usable bytes. The crash would become a heap overflow on line 32, or stay a `NULL` dereference |
| replace `malloc` with `calloc` | **Irrelevant** | the allocation is never reached; zeroing memory changes nothing |
| guard `free(nums)` with `if (nums)` | **Unnecessary** | `free(NULL)` is already a no-op, and line 36 is never reached |

The most misleading proposal was `malloc(0)`. It sounds precise because `n` is 0 and `malloc(0)` really can return `NULL`, but it describes a path the program never takes. Reading lines 9 and 10 is enough to reject it.

## 7. Suggested Fix (Optional, Not Applied)

> **Suggested fix only.** The program was not modified for this analysis.

Check the return value before any access, as the function's contract requires:

```c
	nums = allocate_numbers(n);
	if (nums == NULL)
	{
		fprintf(stderr, "allocate_numbers failed for n=%d\n", n);
		return (1);
	}

	nums[0] = 42;
```

This handles both `NULL` paths of `allocate_numbers` (`n <= 0` and `malloc` failure). Whether `n = 0` is a valid request is a design decision for the caller; the check makes the program correct either way.

## Takeaway

1. **The segfault is the last link, not the bug.** The bug is the missing check between lines 30 and 32; the crash is the kernel's response to a write at address 0.
2. **Separate the trigger from the defect.** `n = 0` triggers the crash, but any `NULL` return would cause the same crash.
3. **A crash needs an unmapped or forbidden address.** Address 0 is never mapped, so this crash is repeatable; dead heap memory is still mapped, so use-after-free often is not.
4. **Find the first invalid access.** Line 32 crashes before lines 34 and 36 can, and both of those would behave differently anyway.
5. **An AI proposal must match the executed path.** `malloc(0)` and heap overflow both describe code that never runs.
