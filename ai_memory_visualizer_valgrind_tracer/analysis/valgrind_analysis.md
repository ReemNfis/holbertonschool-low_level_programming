# Valgrind Analysis

Author: Reem Alnufaisi ([ReemNfis](https://github.com/ReemNfis))

This file goes through every issue Valgrind reports for `heap_example.c` and `aliasing_example.c`. For each one I wrote what type of error it is, which memory object it involves, and what went wrong with that object's lifetime or ownership. The memory maps I refer to are in [`memory_maps.md`](./memory_maps.md).

## Methodology

I built the programs with the provided `Makefile`. It uses `-g`, so every report has file names and line numbers. Then I ran each program with:

```
valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes -s ./<program>
```

- `--leak-check=full` shows each leaked block separately, with the place where it was allocated.
- `--show-leak-kinds=all` shows the four leak kinds. Without it, Valgrind only shows definitely lost and possibly lost.
- `--track-origins=yes` shows where an uninitialized value came from, if one is used.
- `-s` repeats the list of errors at the end with how many times each one happened.

I gave each report to an AI tool to get a first interpretation, then compared what it said with the code and with my memory maps. The explanations I had to correct are in section 5.

`aliasing_example.c` needs `-Wno-error=use-after-free` to compile on GCC 12 or newer. The reason is in `memory_maps.md`.

## Summary of Findings

| # | Program | Valgrind says | Type | Memory object | Where the misuse is |
|---|---|---|---|---|---|
| H1 | `heap_example` | `6 bytes in 1 blocks are definitely lost` | memory leak due to lost ownership | Alice's `name` block (6 bytes, `"Alice\0"`) | line 69, inside `person_free_partial` at line 41 |
| A1 | `aliasing_example` | `Invalid read of size 4` at line 42 | use-after-free, read | `b[2]`, bytes 8 to 11 of the freed 20-byte block | line 42 |
| A2 | `aliasing_example` | `Invalid write of size 4` at line 44 | use-after-free, write | `b[3]`, bytes 12 to 15 of the same block | line 44 |
| A3 | `aliasing_example` | `Invalid read of size 4` at line 45 | use-after-free, read | `b[3]`, bytes 12 to 15 of the same block | line 45 |
| | all programs | no uninitialized value report | none | | |
| | `stack_example` | `0 errors`, all heap blocks freed | no issue | | |

A1, A2 and A3 come from the same mistake. The block's lifetime ended at line 38, and the program kept using it through `b`.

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

This is a memory leak of the kind "definitely lost", which means that when the program ends, there is no pointer to this block anywhere.

The block is 6 bytes and was allocated at line 21 during the call from line 51. That call is `person_new("Alice", 30)`, so the block is `"Alice\0"`: 5 letters and the `'\0'`. It is Alice's `name`. Bob's `name` is only 4 bytes, and it was freed.

Lines 21 and 51 show where the block was allocated, not where the mistake is. A leak does not happen on one specific line. It is a `free` that never happens, so the only thing Valgrind can show is where the block came from.

To find the real cause I followed the ownership of the block:

| Step | Line | What happens |
|---|---|---|
| 1 | 21 | N1 is allocated, and its only address is stored in `P1.name`, inside the struct |
| 2 | 51 | `alice` receives P1, so `main` now owns P1, and through it, N1 |
| 3 | 69 → 41 | `person_free_partial(alice)` frees P1 only |
| 4 | 41 | P1 is freed, so `P1.name`, the only pointer to N1, is gone with it |
| 5 | 71 | the program ends and N1 is still allocated, with no way to reach it |

The mistake is at line 41: the struct is freed while it still owns another block. Bob does not have this problem, because lines 66 and 67 free his `name` first and then the struct. That is why only one block leaks.

The numbers in the summary also match. There are 5 allocations: P1, N1, P2, N2, and one 4096-byte buffer that `printf` uses (4096 + 16 + 6 + 16 + 4 = 4138). There are 4 frees: N2, P2, P1 and the `printf` buffer. The one missing is N1. A definitely lost block counts as an error, so the error summary shows 1.

## 2. aliasing_example.c

The three errors are about the same block: 20 bytes (`5 * sizeof(int)`) allocated at line 12 in `make_numbers`, which was called from line 30, and freed at line 38 through `a`. From my memory map, `b` holds the same address since line 34.

### A1: Use-after-free read at line 42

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

This is a use-after-free read. Size 4 is one `int`, and 8 bytes inside the block means index 2 (2 × 4), so the object is `b[2]`. The block was freed at line 38, and line 42 reads it through `b`. `free(a)` did not change `b`, so `b` still has the address of the freed block.

This report has three parts, and together they tell the whole story: where the bad access happened (line 42), where the block was freed (line 38), and where it was allocated (line 12, called from line 30).

### A2: Use-after-free write at line 44

```
Invalid write of size 4
   at 0x109315: main (aliasing_example.c:44)
 Address 0x4a7f08c is 12 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
```

This is a use-after-free write to `b[3]`, which is bytes 12 to 15 (3 × 4). It is worse than the read in A1. After a small block is freed, glibc uses bytes 8 to 15 of it for its own information, so writing `1234` there damages the allocator's data. The program does not crash because no `malloc` or `free` happens after this line.

### A3: Use-after-free read at line 45

```
Invalid read of size 4
   at 0x109323: main (aliasing_example.c:45)
 Address 0x4a7f08c is 12 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
```

This is again a use-after-free read of `b[3]`, the value that A2 just wrote. The output `wrote b[3]=1234` looks correct, but it only means that the freed memory still had what A2 put there.

### Why these are not overflows

All three reports say "inside a block ... free'd", and both offsets (8 and 12) are inside the 20 bytes. So the problem is not the index. The problem is that the block was already freed. If the block were still allocated and the index were too big, Valgrind would say "bytes after a block ... alloc'd".

### What Valgrind does not report

Valgrind says nothing about line 40. That line prints the value of `b`, and `b` is a normal variable in `main`'s frame. Printing it does not touch the freed block. The line is still wrong, because CERT MEM30-C says that using a freed pointer's value in any way is undefined behavior.

`a` is dangling after line 38 too. It is never used again, so Valgrind has nothing to report about it.

There is no leak in this program: Valgrind says "All heap blocks were freed". The block was freed once. The mistake is using it after that, not forgetting to free it.

### The order at the end of the report

With `-s`, the list at the end shows the errors in the order 45, 44, 42. That is the opposite of the order they happened in. The list is sorted by count, and each error happened once. The real order is the one Valgrind prints while the program is running: 42, then 44, then 45.

## 3. Uninitialized Memory

None of the programs gave `Conditional jump or move depends on uninitialised value(s)` or `Use of uninitialised value`. I checked the places where it could have happened, to make sure nothing was missed. Valgrind only reports an uninitialized value when it is used in a decision or in the output, and in these programs every value is either written before it is read, or never read:

| Place | Program | Why there is no report |
|---|---|---|
| `local_buf[2]` to `[15]` | `stack_example` | never read; `printf` only reads `local_buf[0]` with `%c` |
| the 20-byte block from `malloc` | `aliasing_example` | the loop at lines 16 and 17 writes all 5 integers before anything reads them |
| the 4 padding bytes in each `Person` | `heap_example` | never read; only `name` and `age` are used |
| the `name` blocks | `heap_example` | every byte, including `'\0'`, is written at lines 28 to 30 before it is printed |

## 4. stack_example.c

```
total heap usage: 1 allocs, 1 frees, 4,096 bytes allocated
All heap blocks were freed -- no leaks are possible
ERROR SUMMARY: 0 errors from 0 contexts
```

This program does not call `malloc` at all. The one allocation is the `printf` buffer. No address leaves its frame, so there is no invalid access.

`0 errors` here does not prove that `local_buf` is safe. Memcheck does not check the bounds of arrays on the stack. The result is clean because the program never writes after index 1.

## 5. AI Review

I used the AI's interpretation of each report as a starting point only. Three of its explanations were wrong or partly wrong.

### Correction 1: where the leak is

The AI said that Valgrind points to `heap_example.c:21`, so the mistake is in `person_new`, which forgets to free `p->name`.

`person_new` must not free `p->name`. It creates the name and gives it to the caller inside the struct. Bob's `name` was also created at line 21, and it was freed correctly at line 66 and did not leak. One line cannot be the cause when it created one block that leaked and one that did not. For a leak, Valgrind shows where the block was allocated, not where the mistake happened. The mistake is in `person_free_partial` at line 41, which frees the owner and leaves what it owns. So it is a leak due to lost ownership, and it belongs to the freeing code, not to the allocation.

### Correction 2: three errors, three bugs?

The AI said that `ERROR SUMMARY: 3 errors from 3 contexts` means three separate memory bugs.

This is only partly true. There are three invalid accesses, but only one lifetime mistake: the block ended at line 38 while `b` was still being used. Removing the uses of `b` after line 38, or moving `free(a)` after line 45, would remove all three errors together. The number of contexts tells where the program touched freed memory, not how many mistakes there are.

### Correction 3: line 40

The AI said that line 40 uses `b` after `free`, so Valgrind should have reported it, and it missed one invalid read.

Line 40 reads `b` itself, which is an 8-byte variable in `main`'s frame. That variable is still alive and has a value. The line never uses `b` to access memory, so the freed block is not touched. Memcheck checks memory accesses, so it is right not to report anything. The line is still undefined behavior under CERT MEM30-C, but that is a rule of the C language, and a memory checker cannot see it.

## Takeaway

1. Each Valgrind report describes one memory event: the access, the block, and where that block was allocated and freed.
2. For a leak, the report shows where the block was created, not where the mistake is. Following the ownership leads to the line that should have freed it.
3. Several errors can come from one mistake. Here, three use-after-free reports come from one block that was freed too early.
4. The last word of the `Address` line matters: `free'd` means the block was already freed, and `alloc'd` with "after" means the access went past its end.
5. When Valgrind reports nothing, there is still a reason for it. I checked the reason for each case instead of assuming the code is safe.
