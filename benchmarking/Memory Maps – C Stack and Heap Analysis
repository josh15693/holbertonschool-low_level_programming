# Memory Maps – C Stack and Heap Analysis

## 1. Stack vs Heap

- **Stack:** Stores function calls, parameters and local variables. Each recursive call creates a new stack frame.
- **Heap:** Used for dynamically allocated memory through functions such as `malloc()` and `calloc()`. This program does not use heap allocation.

## 2. Step-by-step Memory Maps

### Stage 1 – Program starts

The program starts in `main()` and calls `walk_stack(0, 3)`.

- `main()` remains active while `walk_stack()` executes.
- A new stack frame is created for `walk_stack()`.

### Stage 2 – Recursive calls

Each time `walk_stack()` calls itself, another stack frame is created.

The stack builds up like this:


walk_stack() depth 3: marker = 30
walk_stack() depth 2: marker = 20
walk_stack() depth 1: marker = 10
walk_stack() depth 0: marker = 0
main()


Each frame has its own `depth`, `max_depth` and `marker` variables. Earlier frames remain in memory while newer calls execute.

### Stage 3 – Pointers and local variables

Inside `dump_frame()`, the program creates three local variables:


int local_int = 100 + depth;
char local_buf[16];
int *p_local = &local_int;


For a call at depth 0, the memory relationship looks like this:


local_int = 100
Address: 0x1000

p_local = 0x1000
          |
          v
      local_int

local_buf[0] = 'A'
local_buf[1] = '\0'


*Note: The memory address is an example, not an actual address from the program.*

`p_local` stores the address of `local_int`, allowing both to access the same integer. This is called pointer aliasing.

Each call to `dump_frame()` creates its own separate variables.

### Stage 4 – Function returns

When `depth` reaches 3, recursion stops because the condition `depth < max_depth` is false.

The functions then return in reverse order:


depth 3 → depth 2 → depth 1 → depth 0


Each function's stack frame is released when it returns, and its local variables reach the end of their lifetimes.

### Stage 5 – Heap memory

This program does not use dynamic memory allocation.

malloc() calloc() realloc() and free() are not used. 

There is no heap memory to release.

## 3. Variable Lifetimes

| Variable | When its lifetime ends |
|---|---|
| `depth`, `max_depth`, `marker` | When their `walk_stack()` call returns |
| `local_int`, `local_buf`, `p_local` | When their `dump_frame()` call returns |
| `label` | When its `dump_frame()` call returns |

The string literals `"enter"` and `"exit"` exist for the entire program.

## 4. AI Explanation Review and Correction

The initial AI explanation did not clearly distinguish between a pointer's lifetime and the lifetime of the variable it references.

**Correction:** `p_local` and `local_int` both exist while `dump_frame()` is running. When the function returns, both cease to exist. The pointer does not keep the integer alive. This program does not leave behind a dangling pointer because both variables have the same lifetime.

## 5. Conclusion

This program demonstrates how recursion creates separate stack frames, how pointers store memory addresses, and how local variables reach the end of their lifetimes when functions return. It does not use heap memory or dynamic allocation.
