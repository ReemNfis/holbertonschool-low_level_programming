# Memory Maps

Author: Reem Alnufaisi ([ReemNfis](https://github.com/ReemNfis))

This file follows `stack_example.c`, `aliasing_example.c` and `heap_example.c` step by step. For each program I wrote what is on the stack, what is on the heap, how long every object stays valid, and which pointers point to the same memory.

## Methodology

I built the programs with the provided `Makefile`:

```
gcc -Wall -Wextra -Werror -pedantic -std=gnu89 -g
```

I ran each program normally first and wrote down its output. After that I used:

- `valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes` to check what I expected about the heap
- `valgrind --trace-malloc=yes` to get the exact size of every allocation
- `gdb` to read the stack pointer inside each frame
- `objdump -d` to see how many bytes each function reserves for its frame

I asked an AI tool to generate the first version of the maps from the source code, then checked every point against the real output. The mistakes I found are in section 4.

Addresses change on every run because of ASLR, so I compare the differences between addresses, not the addresses themselves.

One build problem: `aliasing_example.c` does not compile on GCC 12 or newer with this `Makefile`. These versions include `-Wuse-after-free` in `-Wall`, and `-Werror` turns the three uses of `b` after `free(a)` (lines 42, 44 and 45) into errors. It compiles on GCC 9 (Ubuntu 20.04). On my machine I added `-Wno-error=use-after-free` for this program only.

### Memory regions

| Region | What is there | How long it lives |
|---|---|---|
| Stack | one frame for each function call that has not returned yet: parameters, local variables, saved `rbp`, return address | from the start of the call until `return` |
| Heap | blocks returned by `malloc` | from `malloc` until `free` |
| Read-only data | string literals like `"enter"` and `"Alice"` | the whole program, and it cannot be written |

## 1. stack_example.c

This program has no heap at all. `main` calls `walk_stack(0, 3)`, and every `walk_stack` calls `dump_frame` once when it starts and once before it returns.

### Key execution points

| Line | What happens | Effect on memory |
|---|---|---|
| 19 | `walk_stack(d, 3)` starts | a new frame with `depth`, `max_depth` and `marker = d * 10` |
| 22 | `dump_frame("enter", d)` | a new frame on top with `label`, `depth`, `local_int`, `local_buf[16]` and `p_local` |
| 17 | `dump_frame` returns | its frame ends |
| 26 | `walk_stack(d + 1, 3)` while `d < 3` | a new `walk_stack` frame, one level deeper |
| 28 | `dump_frame("exit", d)` | a new `dump_frame` frame, not the old one |
| 30 | `walk_stack(d)` returns | frames are removed in the order 3, 2, 1, 0 |

### What the run showed

| Frame | `&marker` | `marker` | Difference |
|---|---|---|---|
| `walk_stack(0)` | `0x7ffd684d89a4` | 0 | |
| `walk_stack(1)` | `0x7ffd684d8974` | 10 | `-0x30` |
| `walk_stack(2)` | `0x7ffd684d8944` | 20 | `-0x30` |
| `walk_stack(3)` | `0x7ffd684d8914` | 30 | `-0x30` |

Each deeper call has a lower address, so the stack grows down. The difference is always `0x30`, which is 48 bytes. The disassembly explains this number: `walk_stack` reserves 32 bytes for its locals (`sub $0x20,%rsp`), and 16 more bytes are used by the saved `rbp` and the return address. `dump_frame` takes 80 bytes the same way (`sub $0x40,%rsp` + 16).

At the deepest point, inside `dump_frame("enter", 3)`, there are 6 frames on the stack at the same time: `main`, four `walk_stack` frames and one `dump_frame` frame.

`label` is a parameter, so the pointer itself is on the stack, but the text it points to (`"enter"` or `"exit"`) is in read-only data. In `local_buf`, only `[0]` and `[1]` get a value. `[2]` to `[15]` keep whatever was in that memory before, and the program never reads them.

### Lifetimes

| Object | Starts | Ends |
|---|---|---|
| `marker` of `walk_stack(d)` | when `walk_stack(d)` starts | when `walk_stack(d)` returns, after its exit dump |
| the locals of one `dump_frame` call | when that call starts | at the end of that call, line 17 |
| `"enter"`, `"exit"` | when the program starts | when the program ends |

The `marker` of `walk_stack(0)` lives the longest, because its frame stays under all the deeper calls. The locals of `dump_frame` only exist for a few lines.

### Aliasing

`p_local` holds the address of `local_int` (`0x7ffd684d8954` at depth 0), so they refer to the same `int`. They are in the same frame and they end at the same moment, so `p_local` can never become dangling. No address in this program leaves the frame it belongs to, so there is no dangling pointer here.

### Same address, different variable

In the output, `[enter] depth=3` and `[exit] depth=3` print the same `&local_int=0x7ffd684d88c4`. At first this looks like one variable that stayed alive, but these are two different calls. The first `local_int` ended when the first `dump_frame` returned. The second call was created later, in the same position, because the stack pointer of `walk_stack(3)` was the same both times.

I checked with `gdb` that memory from a finished frame is used again by the next call, even when it is a different function:

| Moment | `rsp` | Frame range |
|---|---|---|
| inside `walk_stack(0)` | `0x7fffffff7380` | |
| inside `dump_frame("enter", 0)` | `0x7fffffff7330` | `0x7330` to `0x737f` |
| inside `walk_stack(1)`, after that `dump_frame` returned | `0x7fffffff7350` | `0x7350` to `0x737f` |

The frame of `walk_stack(1)` is placed on memory that was the frame of `dump_frame("enter", 0)` just before. After a function returns, its bytes are not cleared, but they do not belong to it anymore, and the next call writes over them.

## 2. aliasing_example.c

Here there is one heap block, two pointers to it, and then the block is used after `free`.

### Memory map

| After line | `a` (stack) | `b` (stack) | Heap block (20 bytes) | Owner |
|---|---|---|---|---|
| 26 | `NULL` | `NULL` | not created yet | |
| 12, inside `make_numbers` | `NULL` | `NULL` | allocated, values not set | `arr` |
| 17 | `NULL` | `NULL` | `{0, 11, 22, 33, 44}` | `arr` |
| 30 | `0x55b38edb32b0` | `NULL` | same | `a` |
| 34 | `0x55b38edb32b0` | `0x55b38edb32b0` | same | `a`, and `b` is a second name for it |
| 38 | `0x55b38edb32b0` | `0x55b38edb32b0` | freed | nobody |
| 44 | no change | no change | bytes 12 to 15 of the freed block are overwritten | nobody |

When `make_numbers` returns at line 19, its frame ends, and `arr`, `i` and `n` end with it. The heap block does not end, because it is not part of the frame. Its address is returned and stored in `a` at line 30, so from that point `main` owns the block and is the one who must free it.

At line 34, `b = a` copies the address only. It does not copy the five integers. From here `a` and `b` are two names for the same 20 bytes.

At line 38, `free(a)` frees the block. It does not change `a`, and it does not change `b`. Both still hold `0x55b38edb32b0`, and both are dangling now. The program's message at line 40 only says `b` is dangling, but `a` is in exactly the same state.

Lines 42, 44 and 45 use `b` after the free. `b[2]` is bytes 8 to 11 of the block, and `b[3]` is bytes 12 to 15. So the program reads the freed block twice and writes into it once.

### Lifetimes

| Object | Starts | Ends |
|---|---|---|
| `arr`, `i`, `n` of `make_numbers` | line 4 | line 19 |
| the heap block | line 12 (`malloc`) | line 38 (`free(a)`) |
| `a`, `b`, `n` of `main` | line 22 | line 47 |
| `a` and `b` as pointers that can be used | line 30 and line 34 | line 38 |

The block lives longer than the function that created it, but it ends before the two variables that point to it. This difference is the reason for all three errors.

### Checking with Valgrind

```
Invalid read of size 4
   at main (aliasing_example.c:42)
 Address 0x4a7f088 is 8 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
 Block was alloc'd at
   by make_numbers (aliasing_example.c:12)
   by main (aliasing_example.c:30)

Invalid write of size 4   at main (aliasing_example.c:44)   12 bytes inside, free'd
Invalid read of size 4    at main (aliasing_example.c:45)   12 bytes inside, free'd
ERROR SUMMARY: 3 errors from 3 contexts
```

This matches the map. `size 4` is one `int`. 8 bytes inside the block is `b[2]`, and 12 bytes inside is `b[3]`. The word `free'd` shows that the block was already freed, so this is use-after-free and not an overflow.

Valgrind does not report line 40. That line prints the value of `b`, which is a variable in `main`'s frame, and it does not read the freed block. It is still not allowed: CERT MEM30-C counts any use of a pointer's value after `free` as undefined behavior.

I ran the program twice normally and once under Valgrind, and the line `reading b[2]` gave a different value each time:

| Run | `reading b[2]` |
|---|---|
| normal, run 1 | `-1462932672` |
| normal, run 2 | `1745172751` |
| under Valgrind | `22` |

The reason is explained in section 4, correction 1.

## 3. heap_example.c (optional)

Two `Person` structs. Each one owns a heap string, and one of those strings is never freed.

### Allocations

I got the sizes from `valgrind --trace-malloc=yes`:

| Block | Size | Created at | Content | Freed at |
|---|---|---|---|---|
| P1 (`alice`) | 16 | line 14, first call | `name` (8 bytes) + `age` (4) + 4 bytes of padding | line 41 |
| N1 | 6 | line 21, first call | `"Alice\0"` | never |
| P2 (`bob`) | 16 | line 14, second call | `name` + `age = 41` | line 67 |
| N2 | 4 | line 21, second call | `"Bob\0"` | line 66 |

### Memory map at line 65

| Name | Region | Value |
|---|---|---|
| `alice` | stack | `0x5588c71422b0`, points to P1 |
| `bob` | stack | `0x5588c71422f0`, points to P2 |
| P1 | heap | `name = 0x5588c71422d0` (N1), `age = 30` |
| N1 | heap | `"Alice\0"` |
| P2 | heap | `name = 0x5588c7142310` (N2), `age = 41` |
| N2 | heap | `"Bob\0"` |
| `"Alice"`, `"Bob"` | read-only data | the original strings; the copy loop only reads them |

There are two levels of ownership here. `main` owns P1 and P2, and each `Person` owns its `name` block. Inside `person_new`, `p` ends at `return p;`, and the ownership goes to `alice` or `bob`.

Bob is freed correctly at lines 66 and 67: first his `name`, then the struct. Alice is freed with `person_free_partial`, which frees the struct only. The only pointer to N1 was `P1.name`, and it was inside the struct that was just freed, so after line 41 there is no way to reach N1 anymore.

### Checking with Valgrind

```
in use at exit: 6 bytes in 1 blocks
total heap usage: 5 allocs, 4 frees, 4,138 bytes allocated
6 bytes in 1 blocks are definitely lost in loss record 1 of 1
   by person_new (heap_example.c:21)
   by main (heap_example.c:51)
```

The 6 bytes are `"Alice\0"`. Line 21 is where the block was allocated, and line 51 shows it was in the first call (Alice), not the second one. The 5 allocations are my 4 blocks plus one 4096-byte buffer that `printf` allocates for itself (4096 + 16 + 6 + 16 + 4 = 4138).

## 4. AI Review

The first maps came from the AI reading the code only, before I ran anything. Four of its explanations were wrong or missing something.

### Correction 1: `b[2]` after `free(a)`

The AI said that `free` does not erase memory, so line 42 prints the old value, `22`.

In my normal runs it printed `-1462932672` and `1745172751`. It printed `22` only under Valgrind. The reason is that glibc stores its own information inside a small block after it is freed. Bytes 0 to 7 become the pointer to the next free block, and bytes 8 to 15 become a key (on glibc 2.34 and newer it is a random value, and I tested on 2.39). `b[2]` is bytes 8 to 11, so it reads part of that key, and that is why the number changes every run. Valgrind uses its own `malloc` and `free`, which do not write anything into freed blocks, so `22` is still there.

The AI also missed what line 44 does. `b[3] = 1234` writes over bytes 12 to 15, which are part of glibc's key, so it damages the allocator's own data. The program only survives because it ends before any other `malloc` or `free`.

### Correction 2: which pointer is dangling

The AI followed the message printed at line 40 and said that `b` is the dangling pointer, while `a` was just freed.

`free(a)` frees the block that `a` points to. The variable `a` itself does not change. After line 38, `a` and `b` both hold `0x55b38edb32b0`, so both of them are dangling. If the code used `a[2]`, it would be the same use-after-free.

### Correction 3: definitely lost or indirectly lost

The AI said that N1 can only be reached through the struct, so Valgrind would report it as indirectly lost.

Valgrind reported `definitely lost: 6 bytes` and `indirectly lost: 0 bytes`. A block is indirectly lost when the pointers to it are inside another block that was leaked. P1 was not leaked here. It was freed at line 41, and Valgrind does not look inside freed blocks for pointers. So no pointer to N1 exists anywhere, and that makes it definitely lost.

### Correction 4: `local_int` on enter and exit

The AI saw that `[enter]` and `[exit]` at the same depth print the same `&local_int`, and concluded that the variable stays alive during the recursion.

`dump_frame` returns at line 17, so its `local_int` ends right there. The exit call creates a new frame in the same position. The `gdb` table in section 1 shows that this memory is even used by `walk_stack(1)` between the two calls.

## Takeaway

1. When a function returns, its variables stop existing. The bytes are not cleared, but they are no longer theirs, and the next call writes over them. The same address does not mean the same variable.
2. A heap block lives from `malloc` to `free`, no matter which function created it. The owner is whoever receives its address.
3. Copying a pointer gives the block a second name, not a second copy. After `free`, every name that points to it is dangling.
4. When a struct owns a heap field, the field must be freed before the struct. If only the struct is freed, the field is definitely lost.
5. Getting the expected value does not mean the code is correct. The same use-after-free gave `22` under Valgrind and a random number without it.
