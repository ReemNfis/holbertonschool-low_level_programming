# Valgrind Analysis

Author: Reem Alnufaisi ([ReemNfis](https://github.com/ReemNfis))

Every issue Valgrind reports for `heap_example.c` and `aliasing_example.c`, classified, mapped to the memory object involved, and explained as a lifetime or ownership violation. The memory maps referenced here are in [`memory_maps.md`](./memory_maps.md).

## Methodology

All programs were built with the provided `Makefile` (`-g` gives file and line numbers in every report) and run with:

```
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes -s ./<program>
```

- **`--leak-check=full`:** shows each leaked block with the stack trace of its allocation, not only a total.
- **`--show-leak-kinds=all`:** shows all four leak kinds. The default shows only `definite` and `possible`.
- **`--track-origins=yes`:** if an uninitialized value is used, reports where it was created.
- **`-s`:** lists every error context again at the end, with its count.
- **AI:** each report was first interpreted by an AI tool. Every explanation was then checked against the code and the memory maps. Section 5 lists what was wrong.
- **Build note:** `aliasing_example.c` was built with `-Wno-error=use-after-free` added, because GCC 12 and newer refuse it under `-Werror` (see `memory_maps.md`).

## Summary of Findings

| # | Program | Valgrind report | Classification | Memory object | Misuse at |
|---|---|---|---|---|---|
| H1 | `heap_example` | `6 bytes in 1 blocks are definitely lost` | memory leak due to lost ownership | N1: Alice's `name`, 6 bytes, `"Alice\0"` | line 69 → 41 |
| A1 | `aliasing_example` | `Invalid read of size 4`, line 42 | use-after-free (read) | `b[2]`, bytes 8 to 11 of the freed 20-byte block | line 42 |
| A2 | `aliasing_example` | `Invalid write of size 4`, line 44 | use-after-free (write) | `b[3]`, bytes 12 to 15 of the same block | line 44 |
| A3 | `aliasing_example` | `Invalid read of size 4`, line 45 | use-after-free (read) | `b[3]`, bytes 12 to 15 of the same block | line 45 |
| | all programs | no `uninitialised value` report | none | | |
| | `stack_example` | `0 errors`, all heap blocks freed | clean | | |

A1, A2 and A3 have **one root cause**: the block's lifetime ended at line 38 while an alias to it was still in use.

## 1. heap_example.c

### H1: Memory leak due to lost ownership

```
HEAP SUMMARY:
    in use at exit: 6 bytes in 1 blocks
  total heap usage: 5 allocs, 4 frees, 4,138 bytes allocated

6 bytes in 1 blocks are definitely lost in loss record 1 of 1
   at 0x4846828: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
   by 0x109211: person_new (heap_example.c:21)
   by 0x1092FA: main (heap_example.c:51)

LEAK SUMMARY:
   definitely lost: 6 bytes in 1 blocks
   indirectly lost: 0 bytes in 0 blocks
ERROR SUMMARY: 1 errors from 1 contexts
```

- **Type:** memory leak, kind *definitely lost*: no pointer to the block exists anywhere when the program ends.
- **Object:** 6 bytes allocated at line 21 during the call from line 51, so it is `"Alice\0"` (5 letters + `'\0'`), the `name` block of `alice`. Bob's `name` is 4 bytes and was freed.
- **Where the report points:** lines 21 and 51 are where the block was **born**, not where the mistake is. Valgrind reports the allocation site of a leak because the leak has no single line: it is the absence of a `free`.

**Ownership chain:**

| Step | Line | What happens |
|---|---|---|
| 1 | 21 | N1 is allocated; its only address is stored in `P1.name`, inside the struct |
| 2 | 51 | ownership of P1, and through it of N1, moves to `alice` in `main` |
| 3 | 69 → 41 | `person_free_partial(alice)` frees P1 only |
| 4 | 41 | P1 is dead, so `P1.name`, the only pointer to N1, no longer exists as valid memory |
| 5 | 71 | the program ends with N1 still allocated and unreachable |

The misuse is at line 41: freeing an owner before what it owns. Bob is freed correctly at lines 66 and 67 (inner block first, then the struct), which is why only one block leaks.

**Counts:** 5 allocs = P1, N1, P2, N2 + one 4096-byte buffer allocated by `printf` (4096 + 16 + 6 + 16 + 4 = 4138). 4 frees = N2, P2, P1, and the `printf` buffer. The missing free is N1. A definite leak counts as one error, so `ERROR SUMMARY` is `1`.

## 2. aliasing_example.c

All three errors involve the same block: 20 bytes (`5 * sizeof(int)`) allocated at line 12 in `make_numbers` (called from line 30) and freed at line 38 through `a`. From the memory map, `b` holds the same address since line 34.

### A1: Use-after-free read, line 42

```
Invalid read of size 4
   at 0x1092F5: main (aliasing_example.c:42)
 Address 0x4a7f088 is 8 bytes inside a block of size 20 free'd
   at 0x484988F: free (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
   by 0x1092D1: main (aliasing_example.c:38)
 Block was alloc'd at
   at 0x4846828: malloc (in /usr/libexec/valgrind/vgpreload_memcheck-amd64-linux.so)
   by 0x1091E4: make_numbers (aliasing_example.c:12)
   by 0x109272: main (aliasing_example.c:30)
```

- **Type:** use-after-free, read.
- **Object:** `b[2]`. `size 4` is one `int`, and `8 bytes inside` is index 2 (2 × 4).
- **Violation:** the block died at line 38. Line 42 reads it through `b`, an alias that `free(a)` did not change and did not invalidate in the code.
- **How to read it:** three stack traces tell the whole story: the access (`at ... :42`), the death (`free'd ... :38`), and the birth (`alloc'd ... :12`, from `:30`).

### A2: Use-after-free write, line 44

```
Invalid write of size 4
   at 0x109315: main (aliasing_example.c:44)
 Address 0x4a7f08c is 12 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
```

- **Type:** use-after-free, write.
- **Object:** `b[3]`, bytes 12 to 15 (3 × 4).
- **Violation:** writing `1234` into memory the program no longer owns. This is more dangerous than A1: after `free`, glibc uses bytes 8 to 15 of the block for its own data, so this write corrupts the allocator's bookkeeping. Nothing crashes only because no `malloc` or `free` runs afterwards.

### A3: Use-after-free read, line 45

```
Invalid read of size 4
   at 0x109323: main (aliasing_example.c:45)
 Address 0x4a7f08c is 12 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
```

- **Type:** use-after-free, read.
- **Object:** `b[3]` again, the value written by A2.
- **Violation:** same dead block. The output `wrote b[3]=1234` looks correct, but it only shows that the dead memory still held what A2 put there.

### Not inside a block: `free'd` vs `alloc'd`

All three reports say `inside a block ... free'd`. All offsets (8, 12) are within the 20 bytes, so these are not overflows. If the block were alive and the index too large, Valgrind would say `bytes after a block ... alloc'd`.

### What Valgrind does not report

- **Line 40** prints the value of `b`. Valgrind is silent because `b` is a variable in `main`'s frame and printing it does not touch the freed block. The line is still a misuse: CERT MEM30-C treats any use of a freed pointer's value as undefined behavior.
- **`a`** is just as dangling as `b` after line 38, but it is never used again, so there is nothing to report.
- **No leak:** `All heap blocks were freed`. The block was freed once; the bug is using it after, not forgetting it.

### Order of contexts

With `-s`, the final list shows the contexts in the order 45, 44, 42, the reverse of execution. The list is sorted by count, and all three have a count of 1. The real order of events is the one printed while the program runs: 42, then 44, then 45.

## 3. Uninitialized Memory

No program produced `Conditional jump or move depends on uninitialised value(s)` or `Use of uninitialised value`. This is expected, not a sign that something was missed. Valgrind reports an uninitialized value only when it affects a decision or an output, and every candidate in these programs is either written first or never read:

| Candidate | Program | Why no report |
|---|---|---|
| `local_buf[2]` to `[15]` | `stack_example` | never read; `printf` reads only `local_buf[0]` with `%c` |
| the 20-byte block from `malloc` | `aliasing_example` | the loop on lines 16 to 17 writes all 5 integers before any read |
| the 4 padding bytes of each `Person` | `heap_example` | never read; only `name` and `age` are used |
| `name` blocks | `heap_example` | every byte, including `'\0'`, is written on lines 28 to 30 before printing |

## 4. stack_example.c

```
total heap usage: 1 allocs, 1 frees, 4,096 bytes allocated
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

The program itself never calls `malloc`. The single allocation is `printf`'s 4096-byte buffer. No pointer leaves its frame, so no access is invalid. One limit to keep in mind: Memcheck does not check bounds of stack arrays, so a `0 errors` result here does not prove `local_buf` could not overflow. It only reflects that this program never writes past index 1.

## 5. AI Review

The AI's first reading of each report was treated as a starting point. Three explanations were wrong or partly wrong.

### Correction 1: "The leak is a bug in `person_new` at line 21"

- **AI said:** Valgrind points to `heap_example.c:21`, so `person_new` forgets to free `p->name` and should be fixed there.
- **Evidence:** `person_new` must not free `p->name`; it returns it to the caller inside the struct. Bob's `name`, created by the same line 21, is freed correctly at line 66 and does not leak.
- **Why it was wrong:** for a leak, Valgrind's stack trace is the **allocation site**, not the misuse. The same line produced one freed block and one leaked block, so the line cannot be the cause. The misuse is in `person_free_partial` (line 41), which releases the owner without releasing what it owns. The correct classification is "leak due to lost ownership", located at the free path, not at the allocation.

### Correction 2: "Three errors means three separate bugs"

- **AI said:** `ERROR SUMMARY: 3 errors from 3 contexts`, so the program has three independent memory bugs to explain.
- **Why it was wrong:** partly true. There are three invalid accesses, but one lifetime violation: the block ended at line 38 while its alias `b` was still used. Removing the uses of `b` after line 38, or moving `free(a)` after line 45, would make all three disappear at once. Counting contexts measures **where** the program touched dead memory, not **how many** mistakes were made.

### Correction 3: "Valgrind should also report line 40, because it reads a dangling pointer"

- **AI said:** line 40 uses `b` after `free`, so Valgrind missed one invalid read.
- **Why it was wrong:** line 40 reads `b` itself, an 8-byte variable in `main`'s stack frame that is alive and initialized. It never dereferences `b`, so the freed block is not accessed. Memcheck checks memory accesses, so it is correct to stay silent. The line is still undefined behavior under CERT MEM30-C, but that is a language rule, not something a memory checker can see.

## Takeaway

1. **Every report is one memory event:** an access (`at`), a block (`inside` / `after`, `alloc'd` / `free'd`), and that block's birth and death.
2. **A leak points to where the block was born,** not to the mistake. Follow ownership to the free path to find the real cause.
3. **Count root causes, not errors.** Three use-after-free reports came from a single lifetime violation at line 38.
4. **`free'd` means a dead block, `alloc'd` means out of bounds.** The last word of the `Address` line decides the classification.
5. **Silence is not proof.** No uninitialized report and no report on line 40 both have a precise reason; check it instead of assuming the code is safe.
