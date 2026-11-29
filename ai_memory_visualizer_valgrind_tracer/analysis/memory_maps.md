# Memory Maps — AI Memory Visualizer

Programs analyzed: `stack_example.c` (mandatory), `aliasing_example.c` (mandatory), `heap_example.c` (optional).

## Environment and Method

- Built with the provided `Makefile`: `-Wall -Wextra -Werror -pedantic -std=gnu89 -g`.
- `stack_example` and `heap_example` build cleanly.
- `aliasing_example` does **not** build with GCC 12+ : `-Wuse-after-free` is part of `-Wall`, and `-Werror` turns the 3 uses of `b` after `free(a)` (lines 42, 44, 45) into errors. Older GCC (e.g. 9.x on Ubuntu 20.04) builds it. For the analysis it was built with the same flags plus `-Wno-error=use-after-free`, so the compiler still warns but the binary is produced.
- Each program was run normally first. Valgrind (`--leak-check=full --show-leak-kinds=all --track-origins=yes`) and `gdb` were used only to validate the maps.
- Addresses change on every run because of ASLR. Only the **differences** between addresses are meaningful.

### Memory regions used below

| Region | What lives there | Lifetime |
|---|---|---|
| Stack | one frame per active call: parameters, locals, saved `rbp`, return address | from function entry to `return` |
| Heap | blocks returned by `malloc` | from `malloc` to `free` |
| Read-only data (`.rodata`) | string literals (`"enter"`, `"exit"`, `"Alice"`, `"Bob"`, format strings) | whole program, not writable |

---

## 1. stack_example.c

### Key execution points

| # | Point | Memory change |
|---|---|---|
| 1 | `main` calls `walk_stack(0, 3)` (line 35) | frame `walk_stack#0` created |
| 2 | `walk_stack` calls `dump_frame("enter", d)` (line 22) | frame `dump_frame(enter,d)` created on top |
| 3 | `dump_frame` returns | its frame dies; its memory is reusable |
| 4 | recursive call `walk_stack(d + 1, 3)` (line 26), while `d < 3` | new frame `walk_stack#d+1` on top |
| 5 | `d == 3`: no further call; `dump_frame("exit", 3)` (line 28) | a **new** `dump_frame` frame |
| 6 | `walk_stack#d` returns | frames unwind in LIFO order: 3, 2, 1, 0 |

There is **no heap memory** in this program (0 allocations by the program itself; Valgrind's only allocation is `printf`'s internal buffer).

### Frame contents

| Frame | Item | Kind | Value |
|---|---|---|---|
| `walk_stack#d` | `depth`, `max_depth` | parameters (copies) | `d`, `3` |
| | `marker` | local `int` | `d * 10` |
| `dump_frame(label,d)` | `label` | parameter: `const char *` | address of `"enter"` / `"exit"` in `.rodata` (not stack, not heap) |
| | `depth` | parameter (copy) | `d` |
| | `local_int` | local `int` | `100 + d` |
| | `local_buf[16]` | local array | `[0] = 'A' + d`, `[1] = '\0'`, `[2..15]` uninitialized (never read) |
| | `p_local` | local `int *` | `&local_int` |

### Stack map, observed run

`&marker` per depth (from the program's output):

| Frame | `&marker` | `marker` | Difference to previous |
|---|---|---|---|
| `walk_stack#0` | `0x7ffd684d89a4` | 0 | |
| `walk_stack#1` | `0x7ffd684d8974` | 10 | `-0x30` |
| `walk_stack#2` | `0x7ffd684d8944` | 20 | `-0x30` |
| `walk_stack#3` | `0x7ffd684d8914` | 30 | `-0x30` |

- The stack grows **downward**: every deeper call has a lower address.
- Each `walk_stack` frame is exactly **48 bytes** (`0x30`). Disassembly confirms it: `sub $0x20,%rsp` (32 bytes of locals) + saved `rbp` (8) + return address (8).
- `dump_frame`'s frame is **80 bytes** (`sub $0x40,%rsp` + 16).

Deepest point (inside `dump_frame("enter", 3)`), top of the stack first:

| Frame | Alive? | Key addresses |
|---|---|---|
| `dump_frame(enter,3)` | yes | `local_int` `...88c4`, `local_buf` `...88d0` |
| `walk_stack#3` | yes | `marker` `...8914` |
| `walk_stack#2` | yes | `marker` `...8944` |
| `walk_stack#1` | yes | `marker` `...8974` |
| `walk_stack#0` | yes | `marker` `...89a4` |
| `main` | yes | |

Maximum number of live frames: `main` + 4 `walk_stack` + 1 `dump_frame` = **6**.

### Lifetimes

| Object | Starts | Ends |
|---|---|---|
| `marker` of `walk_stack#d` | entry of `walk_stack(d)` | `walk_stack(d)` returns, after the "exit" dump |
| `local_int`, `local_buf`, `p_local` of one `dump_frame` call | entry of that call | that call returns (line 17) |
| `"enter"`, `"exit"` literals | program start | program end |

Every `marker` stays alive during all deeper calls, so `walk_stack#0`'s `marker` lives the longest. Every `dump_frame` local lives only a few lines.

### Aliasing

- `p_local` and `&local_int` hold the same address (`0x7ffd684d8954` at depth 0). This is a **stack-to-stack alias inside the same frame**: both die together, so the alias is always valid while it exists.
- No pointer ever leaves its frame (nothing is returned or stored globally), so there is **no dangling pointer** in this program.

### Two non-obvious facts validated with gdb

**1. "enter" and "exit" at the same depth print the same addresses, but they are different variables.**
`dump_frame("enter", 3)` and `dump_frame("exit", 3)` both print `&local_int=0x7ffd684d88c4`. They are two separate calls. The first frame died when it returned; the second was created later, at the same place, because `walk_stack#3`'s stack pointer had not moved. Same address does not mean same object: the second `local_int` is a new variable whose lifetime starts at the second call.

**2. Dead frames are reused by later calls.**
With `gdb` (ASLR disabled), the stack pointer was:

| Moment | `rsp` | Frame occupies |
|---|---|---|
| inside `walk_stack#0` | `0x7fffffff7380` | |
| inside `dump_frame(enter,0)` | `0x7fffffff7330` | `0x7330`–`0x737f` |
| inside `walk_stack#1` (after that dump returned) | `0x7fffffff7350` | `0x7350`–`0x737f` |

`walk_stack#1` sits in memory that belonged to `dump_frame(enter,0)` a moment earlier. A returned frame is not erased, it simply becomes free space for the next call.

---

## 2. aliasing_example.c

### Key execution points

| Line | Statement | Memory change |
|---|---|---|
| 24–26 | `a = NULL; b = NULL; n = 5;` | `main` frame: `a`, `b`, `n` |
| 30 → 12 | `make_numbers(5)` → `malloc(5 * sizeof(int))` | frame `make_numbers` (`n`, `i`, `arr`); **heap block of 20 bytes** created |
| 16–17 | loop | block = `{0, 11, 22, 33, 44}` |
| 19 → 30 | `return arr;` → `a = ...` | `make_numbers` frame dies (`arr`, `i` die). The **block lives on**; its address is copied into `a`. Ownership transfers to `main`. |
| 34 | `b = a;` | second pointer, same address: **alias** |
| 36 | print | both show the same address; `a[2] == b[2] == 22` |
| 38 | `free(a);` | **block dies**. `a` and `b` are unchanged and **both** dangling |
| 40 | print `b` | only the pointer's value is printed, the block is not read |
| 42 | read `b[2]` | **use-after-free read**, 4 bytes at offset 8 |
| 44 | write `b[3] = 1234` | **use-after-free write**, 4 bytes at offset 12 |
| 45 | read `b[3]` | **use-after-free read**, 4 bytes at offset 12 |
| 47 | `return 0;` | `main` frame dies; no leak (the block was already freed) |

### Memory map

| After line | `a` (stack, `main`) | `b` (stack, `main`) | Heap block (20 bytes) | Owner |
|---|---|---|---|---|
| 26 | `NULL` | `NULL` | does not exist | |
| 12 (inside `make_numbers`) | `NULL` | `NULL` | alive, garbage; `arr` holds its address | `make_numbers` (`arr`) |
| 17 | `NULL` | `NULL` | `{0, 11, 22, 33, 44}` | `make_numbers` |
| 30 | `0x55b38edb32b0` | `NULL` | same | `main` via `a` (`arr` is dead) |
| 34 | `0x55b38edb32b0` | `0x55b38edb32b0` | same | `a`; `b` is a borrower alias |
| 38 | `0x55b38edb32b0` | `0x55b38edb32b0` | **freed** | none |
| 44 | unchanged | unchanged | freed memory overwritten at offset 12 | none |

Byte offsets inside the block: `b[i]` is at offset `i * 4`, so `b[2]` = bytes 8–11 and `b[3]` = bytes 12–15.

### Lifetimes

| Object | Starts | Ends |
|---|---|---|
| `arr`, `i`, `n` of `make_numbers` | line 4 entry | line 19 return |
| heap block (20 bytes) | line 12 `malloc` | line 38 `free(a)` |
| `a`, `b`, `n` of `main` | line 22 entry | line 47 return |
| validity of `a` and `b` as pointers | line 30 / 34 | **line 38**: both dangling from here on |

The block outlives the function that created it (`make_numbers`) and dies before the pointers that refer to it (`a`, `b`). That mismatch, block dead while names still alive, is the entire bug.

### Validation

Valgrind confirms 3 errors, one per illegal access, all pointing to the same block:

```text
Invalid read of size 4
   at main (aliasing_example.c:42)
 Address 0x4a7f088 is 8 bytes inside a block of size 20 free'd
   by main (aliasing_example.c:38)
 Block was alloc'd at
   by make_numbers (aliasing_example.c:12)
   by main (aliasing_example.c:30)

Invalid write of size 4   at main (aliasing_example.c:44)   12 bytes inside ... free'd
Invalid read of size 4    at main (aliasing_example.c:45)   12 bytes inside ... free'd
ERROR SUMMARY: 3 errors from 3 contexts
```

- `size 4` = one `int`. `8 bytes inside` = `b[2]`, `12 bytes inside` = `b[3]`.
- `free'd` (not `alloc'd`) proves the block was already dead: this is use-after-free, not an overflow.
- Line 40 is **not** reported: it reads the value of `b` (stored in `main`'s frame), not the freed block. It is still forbidden by CERT MEM30-C, which treats any use of a freed pointer's value as undefined behavior, but Valgrind only checks memory accesses.

Normal run, twice:

```text
reading b[2]=-1462932672      (run 1)
reading b[2]=1745172751       (run 2)
wrote b[3]=1234
```

Under Valgrind the same line printed `reading b[2]=22`. Explanation in section 4, correction 1.

---

## 3. heap_example.c (optional)

### Key execution points and allocations

Allocation sizes were confirmed with `valgrind --trace-malloc=yes`: `malloc(16)`, `malloc(6)`, `malloc(16)`, `malloc(4)`.

| Line | Statement | Memory change |
|---|---|---|
| 51 → 14 | `person_new("Alice", 30)` → `malloc(sizeof(Person))` | block **P1**, 16 bytes: `name` (8) + `age` (4) + padding (4) |
| 18–19 | length loop | reads the literal `"Alice"` in `.rodata`, `len = 5` |
| 21 | `malloc(len + 1)` | block **N1**, 6 bytes; its address stored **inside P1** (`P1.name`) |
| 28–32 | copy + `age` | N1 = `"Alice\0"`, `P1.age = 30` |
| 33 → 51 | `return p;` | `person_new` frame dies (`p`, `i`, `len`); `alice` = P1. Ownership of P1, and through P1 of N1, moves to `main` |
| 52 | `person_new("Bob", 41)` | block **P2** (16), block **N2** (4, `"Bob\0"`); `bob` = P2 |
| 66 | `free(bob->name)` | N2 dies (reached through P2, which is still alive) |
| 67 | `free(bob)` | P2 dies; `bob` dangling (never used again) |
| 69 → 41 | `person_free_partial(alice)` → `free(p)` | P1 dies. **N1 is never freed**, and the only pointer to it (`P1.name`) was inside P1 |
| 71 | `return 0;` | N1 still allocated: **leak** |

### Memory map at line 65 (both persons built)

| Name | Region | Value / content |
|---|---|---|
| `alice` | stack (`main`) | `0x5588c71422b0` → P1 |
| `bob` | stack (`main`) | `0x5588c71422f0` → P2 |
| P1 | heap, 16 bytes | `name = 0x5588c71422d0` (→ N1), `age = 30` |
| N1 | heap, 6 bytes | `"Alice\0"` |
| P2 | heap, 16 bytes | `name = 0x5588c7142310` (→ N2), `age = 41` |
| N2 | heap, 4 bytes | `"Bob\0"` |
| `"Alice"`, `"Bob"` | `.rodata` | originals, only read |

Each block is 0x20 (32) bytes after the previous one: the requested size rounded up plus glibc's chunk header.

Two levels of ownership: `main` owns P1 and P2; each `Person` owns its `name` block. Freeing a `Person` correctly means **inner block first, then the struct**. Lines 66–67 do this for Bob. `person_free_partial` does only the second half.

### Lifetimes

| Block | Starts | Ends |
|---|---|---|
| P1 | line 14 (1st call) | line 41 |
| N1 | line 21 (1st call) | **never** (lost at line 41) |
| P2 | line 14 (2nd call) | line 67 |
| N2 | line 21 (2nd call) | line 66 |
| `p`, `len`, `i` in `person_new` | each call entry | each `return p;` |

### Validation

```text
in use at exit: 6 bytes in 1 blocks
total heap usage: 5 allocs, 4 frees, 4,138 bytes allocated
6 bytes in 1 blocks are definitely lost in loss record 1 of 1
   at malloc
   by person_new (heap_example.c:21)
   by main (heap_example.c:51)
```

- 6 bytes = `"Alice\0"` (N1). Line 21 is where it was born, line 51 tells which call (Alice, not Bob).
- 5 allocs = 4 by the program + 1 internal `printf` buffer (4096 bytes; 4096 + 16 + 6 + 16 + 4 = 4138).

---

## 4. AI Review: What the AI Got Wrong and How It Was Corrected

AI tool: Claude. The first-pass maps were generated from the source code only, before running anything. Every claim was then checked against the program's output, Valgrind, gdb, or the disassembly. Four claims were wrong or incomplete.

### Correction 1 — "After `free(a)`, `b[2]` still prints 22 because freeing does not erase memory" (aliasing_example)

- **AI claim:** the freed block keeps its old values, so line 42 prints `22`.
- **Evidence:** normal runs printed `-1462932672` and `1745172751`. Only under Valgrind did it print `22`.
- **Why it was wrong:** half true. `free` does not clear the block for the program's benefit, but glibc's allocator **reuses the freed block to store its own bookkeeping**. A freed small chunk goes into the tcache: bytes 0–7 hold the (mangled) next pointer and bytes 8–15 hold a tcache key (a random value on glibc 2.34+, the tcache's address on older versions; tested here on glibc 2.39). `b[2]` is exactly bytes 8–11, so it reads part of that key, which is why it changes every run. Valgrind replaces `malloc`/`free` with its own allocator, which does not write into freed blocks, so the old `22` survives there.
- **Consequence the AI missed:** line 44 (`b[3] = 1234`, bytes 12–15) **overwrites allocator metadata**. The program does not crash only because no other `malloc`/`free` runs afterwards. The output is not "the old value", it is undefined behavior whose result depends on the allocator.

### Correction 2 — "Only `b` is dangling" (aliasing_example)

- **AI claim:** following the program's own message at line 40, `b` is the dangling pointer and `a` is the one that was freed and is "done".
- **Why it was wrong:** `free(a)` frees the **block**, not the variable `a`. It does not change the value of `a` or `b`. After line 38 **both** hold `0x55b38edb32b0` and **both** are dangling. Using `a[2]` would be the same use-after-free. In a memory map, the dangling state belongs to every alias of the freed block.

### Correction 3 — "The leaked name is indirectly lost" (heap_example)

- **AI claim:** N1 is only reachable through the `Person` struct, so Valgrind will report it as *indirectly lost*.
- **Evidence:** Valgrind reports `6 bytes in 1 blocks are definitely lost`, and `indirectly lost: 0`.
- **Why it was wrong:** *indirectly lost* means the only pointers to a block are inside **other leaked blocks**. Here the struct P1 was not leaked, it was **freed** (line 41). Once P1 is freed, Valgrind does not scan its contents, so no pointer to N1 exists anywhere: N1 is *definitely lost*. It would be "indirectly lost" only if P1 itself had been leaked (e.g. if `alice` were overwritten without any `free`).

### Correction 4 — "Each recursion level uses the same `local_int` in `dump_frame`, which is why enter and exit print the same address" (stack_example)

- **AI claim:** since `&local_int` is identical for `[enter]` and `[exit]` at the same depth, the variable persists during the recursion.
- **Why it was wrong:** `dump_frame` returns after printing (line 17), so its `local_int` dies immediately. The "exit" call is a new frame created at the same stack position, because the caller `walk_stack#d` has the same stack pointer both times. gdb shows the space is even reused in between: `walk_stack#1`'s frame (`0x7350`–`0x737f`) occupies memory that belonged to `dump_frame(enter,0)` (`0x7330`–`0x737f`). Same address, different lifetime.

---

## Summary

- **Stack:** one frame per call, growing downward by 48 bytes per `walk_stack` level. Frames die at `return` and their memory is reused by the next call. Same address does not mean same variable.
- **Heap:** a block's lifetime is `malloc` → `free`, independent of the function that created it. Ownership moves to whoever receives the returned address.
- **Aliasing:** `b = a` copies an address, not data. `free` kills the block for every alias, and leaves every alias holding a dangling address.
- **Nested ownership:** a struct that owns a heap field must free the field before the struct. Freeing only the struct turns the field into a *definitely lost* leak.
