# Valgrind Analysis: heap_example

## Summary of findings
| Category | Reported? |
|---|---|
| Memory leak | Yes: 1 block, 6 bytes, definitely lost |
| Invalid read/write | No |
| Use of uninitialised memory | No |


## Issue 1: Leak due to lost ownership
- **Valgrind classification:** definitely lost, 6 bytes in 1 block (loss record 1 of 1)
- **Allocation site (from trace):** malloc at heap_example.c:21 in person_new, called from main at line 51
- **Memory object:** alice->name, the buffer holding "Alice\0" (5 chars + terminator = 6 bytes). Line 51 is the alice call, and 6 bytes matches "Alice\0" (Bob's would be 4).
- **What the trace does NOT show:** Valgrind reports where the block was allocated, not where ownership was lost. That conclusion comes from reading the code.
- **Cause:** line 69 calls person_free_partial(alice), which does free(p) on the struct only. The only pointer to the name buffer was alice->name, inside the struct. Once the struct is freed, no pointer to the buffer remains, so it can never be freed.
- **Lifetime violation:** the buffer should end its life with its owning Person but outlives it. Ownership is lost without release.
- **Contrast:** bob is freed with free(bob->name) then free(bob), so nothing leaks.

## Verifying the heap numbers
- Person = 16 bytes (8-byte pointer + 4-byte int + 4 padding); 2 × 16 = 32
- Names: 6 + 4 = 10, so 42 bytes from my code
- 1,066 − 42 = 1,024 bytes, which is consistent with the stdio buffer allocated by the first printf (hypothesis; see check below)
- Allocs: 4 from my code + 1 stdio buffer = 5
- Frees: bob->name, bob, alice struct, + stdio buffer at exit = 4
- 5 − 4 = 1 block in use at exit = the 6-byte leak

## Why no other errors appear
- No invalid reads/writes: bob->name is freed before bob, and no memory is accessed after free
- No uninitialised use: the name buffer is fully written, including the terminator (line 30)

## AI interpretation and verification
- Claim: the AI stated that the remaining 1,024 bytes (1,066 − 42) was the stdio buffer allocated by printf, as fact.
- Problem: the arithmetic fit, but the claim was unverified when stated, which is overconfident reasoning.
- Verification: valgrind --trace-malloc=yes showed malloc(1024) before my first allocation and its matching free at exit.
- Finding: the claim was correct, but it was only justified after the trace.

# Program 2: aliasing_example

## Summary of findings
| Category | Reported? |
|---|---|
| Memory leak | No: 2 allocs, 2 frees, 0 bytes in use at exit |
| Invalid read/write | Yes: 3 errors (2 invalid reads, 1 invalid write), all use-after-free |
| Use of uninitialised memory | No |

## Memory object involved
- A 20-byte block (5 ints) allocated at aliasing_example.c:12 in make_numbers, called from main at line 30
- Address 0x4a91480. a and b both hold this address, so they are aliases (line 34: b = a)
- Freed once, by free(a) at line 38

## Root cause: use-after-free through a dangling alias
- free(a) ends the block's lifetime. b is a copy of a and was not updated, so it dangles.
- Line 40 prints the value of b without dereferencing it, so Valgrind does not flag it. Using a pointer value is legal; dereferencing it is the error.
- Each Valgrind error has three traces: the faulting access, where the block was freed (line 38), and where it was allocated (line 12 via line 30).

## Offset analysis
Each int is 4 bytes, so index = offset / 4:
- 8 bytes, index 2, matches b[2] at line 42
- 12 bytes, index 3, matches b[3] at lines 44 and 45
- Both offsets are inside the 20-byte block, so these are timing errors (use-after-free), not bounds errors (buffer overflow).

## Issue 1: Invalid read of size 4 (line 42)
- **Type:** use-after-free (read) of b[2]
- **Misuse:** reading through b after the block was freed. Under Valgrind, 22 is still printed because Valgrind does not overwrite freed contents. This is undefined behaviour that looks correct, not safe behaviour. [Add native run result.]

## Issue 2: Invalid write of size 4 (line 44)
- **Type:** use-after-free (write) of b[3]
- **Misuse:** writing into memory the allocator considers free. This is the most serious of the three because it can corrupt allocator metadata or another object if the block has been reused. Nothing reused it here, so there was no visible crash.

## Issue 3: Invalid read of size 4 (line 45)
- **Type:** use-after-free (read) of b[3]
- **Misuse:** same block and same lifetime violation as Issue 2. It is a separate error because Valgrind groups by code location (line 44 is a write, line 45 is a read).

## What these errors are not
- Not a buffer overflow: offsets 8 and 12 are inside the block.
- Not a double free: there is only one free.
- Not a leak: all blocks were freed. The 2 allocs are the 20-byte block and the 1,024-byte stdout buffer.
- Line 38 is not the bug. The free is correct; the later use of b is the bug.

## Comparison
heap_example leaks because ownership is lost without a free. aliasing_example frees correctly but keeps using the memory afterwards. These are opposite lifetime errors.

# AI interpretation and verification

- Claim: the AI suggested setting b = NULL after free(a) as the fix for the use-after-free.
- Problem: b is still dereferenced at lines 42, 44 and 45 (b[2], b[3] write, b[3] read). With b = NULL, each would dereference a NULL pointer, causing a segmentation fault. That makes it a different bug, not a fix.
