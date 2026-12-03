# Valgrind Analysis: heap_example

## Summary of findings
| Category | Reported? |
|---|---|
| Memory leak | Yes: 1 block, 6 bytes, definitely lost |
| Invalid read/write | No |
| Use of uninitialised memory | No |

ERROR SUMMARY: 1 error from 1 context (the leak).

## Issue 1: Leak due to lost ownership
- **Valgrind classification:** definitely lost, 6 bytes in 1 block (loss record 1 of 1)
- **Allocation site (from trace):** `malloc` at `heap_example.c:21` in `person_new`, called from `main` at line 51
- **Memory object:** `alice->name`, the buffer holding "Alice\0" (5 chars + terminator = 6 bytes). Line 51 is the `alice` call, and 6 bytes matches "Alice\0" (Bob's would be 4).
- **What the trace does NOT show:** Valgrind reports where the block was allocated, not where ownership was lost. That conclusion comes from reading the code.
- **Cause:** line 69 calls `person_free_partial(alice)`, which does `free(p)` on the struct only. The only pointer to the name buffer was `alice->name`, inside the struct. Once the struct is freed, no pointer to the buffer remains, so it can never be freed.
- **Lifetime violation:** the buffer should end its life with its owning `Person` but outlives it. Ownership is lost without release.
- **Contrast:** `bob` is freed with `free(bob->name)` then `free(bob)`, so nothing leaks.

## Verifying the heap numbers
- `Person` = 16 bytes (8-byte pointer + 4-byte int + 4 padding); 2 × 16 = 32
- Names: 6 + 4 = 10, so 42 bytes from my code
- 1,066 − 42 = 1,024 bytes, which is consistent with the stdio buffer allocated by the first `printf` (hypothesis; see check below)
- Allocs: 4 from my code + 1 stdio buffer = 5
- Frees: `bob->name`, `bob`, `alice` struct, + stdio buffer at exit = 4
- 5 − 4 = 1 block in use at exit = the 6-byte leak

## Why no other errors appear
- No invalid reads/writes: `bob->name` is freed before `bob`, and no memory is accessed after free
- No uninitialised use: the name buffer is fully written, including the terminator (line 30)

## AI interpretation and verification
- Claim: the AI stated that the remaining 1,024 bytes (1,066 − 42) was the stdio buffer allocated by printf, as fact.
- Problem: the arithmetic fit, but the claim was unverified when stated, which is overconfident reasoning.
- Verification: valgrind --trace-malloc=yes showed malloc(1024) before my first allocation and its matching free at exit.
- Finding: the claim was correct, but it was only justified after the trace.
