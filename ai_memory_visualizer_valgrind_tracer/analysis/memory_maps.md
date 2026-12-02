# stack_example.c

## 1. Stack vs Heap

- **Stack:** Stores function calls, parameters and local variables. Each recursive call creates a new stack frame.
- **Heap:** Used for dynamically allocated memory through functions such as malloc() and calloc(). This program does not use heap allocation.

## 2. Step-by-step Memory Maps

### Stage 1 – Program starts

The program starts in main() and calls walk_stack(0, 3).

- main() remains active while walk_stack() executes.
- A new stack frame is created for walk_stack().

### Stage 2 – Recursive calls

Each time walk_stack() calls itself, another stack frame is created.

The stack builds up like this:


walk_stack() depth 3: marker = 30
walk_stack() depth 2: marker = 20
walk_stack() depth 1: marker = 10
walk_stack() depth 0: marker = 0
main()


Each frame has its own depth, max_depth and marker variables. Earlier frames remain in memory while newer calls execute.

### Stage 3 – Pointers and local variables

Inside dump_frame(), the program creates three local variables:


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

p_local stores the address of local_int, allowing both to access the same integer. This is called pointer aliasing.

Each call to dump_frame() creates its own separate variables.

### Stage 4 – Function returns

When depth reaches 3, recursion stops because the condition depth < max_depth is false.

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

The string literals "enter" and "exit" exist for the entire program.

## 4. AI Explanation Review and Correction

The initial AI explanation did not clearly distinguish between a pointer's lifetime and the lifetime of the variable it references.

**Correction:** p_local and local_int both exist while dump_frame() is running. When the function returns, both cease to exist. The pointer does not keep the integer alive. This program does not leave behind a dangling pointer because both variables have the same lifetime.

# aliasing_example.c

## 1. Stack vs Heap

- **Stack:** Stores function calls, parameters and local variables. main() and make_numbers() each get a frame. a, b, n, i and arr are all stack variables, and each holds an int or a pointer *value*, never the array itself.
- **Heap:** Holds the one dynamically allocated object in this program: the array of 5 ints created by malloc() inside make_numbers(). It lives until free() is called on it.

## 2. Step-by-step Memory Maps

*Note: all addresses below (0x7FD0, 0x5000, ...) are examples, not actual addresses from the program. Only the pattern is real.*

### Stage 1 – Program starts

main() runs and creates its locals:

    STACK                      HEAP
    main:
      a = NULL                 (empty)
      b = NULL
      n = 5

### Stage 2 – make_numbers(5) allocates

make_numbers() gets its own frame, with a *copy* of n. malloc(20) reserves a block on the heap and stores its address in arr.

    STACK                      HEAP
    make_numbers:
      n   = 5   (copy)
      i   = 0                  0x5000: [ ?  ?  ?  ?  ? ]   <- uninitialized
      arr = 0x5000 ----------->
    main:
      a = NULL
      b = NULL
      n = 5

### Stage 3 – The fill loop

The loop writes arr[i] = i * 11. After it finishes, i = 5.

    HEAP
    0x5000: [ 0  11  22  33  44 ]

### Stage 4 – return arr

The value 0x5000 is copied into main's a. Then the make_numbers frame is popped, so n, i and arr stop existing. **The heap block does not**, because heap memory is not tied to the frame that created it.

    STACK                      HEAP
    main:
      a = 0x5000 ------------> 0x5000: [ 0  11  22  33  44 ]   (still live)
      b = NULL
      n = 5

### Stage 5 – b = a creates an alias

Both pointers now hold the same address and refer to the same object.

    STACK                      HEAP
    main:
      a = 0x5000 ----+
                     +-------> 0x5000: [ 0  11  22  33  44 ]
      b = 0x5000 ----+

a[2] and b[2] both read 22. A write through either pointer is visible through the other. This is pointer aliasing.

### Stage 6 – free(a)

free() receives a **copy** of a's value, so it cannot set a to NULL. The block is returned to the allocator, and **both** pointers keep the old address.

    STACK                      HEAP
    main:
      a = 0x5000 ----+
                     +-------> 0x5000: [ FREED - no longer owned by the program ]
      b = 0x5000 ----+

a and b are now dangling pointers. Freeing through one alias invalidated the other, and nothing in the program records this.

### Stage 7 – Use after free

Three accesses go through the dangling pointer b:

| Access | Byte offset in block | What it does |
|---|---|---|
| `b[2]` (read) | 8 | reads memory the program no longer owns |
| `b[3] = 1234` (write) | 12 | writes into memory the program no longer owns |
| `b[3]` in `printf` (read) | 12 | reads it back |

Printing the pointer value b itself (printf("%p", b)) is **not** one of these. It reads the stack variable b, not the freed block.

### Stage 8 – Program ends

main() returns and its frame is popped. The block was freed once, so there is no leak. The bug is the three accesses in Stage 7.

## 3. Variable Lifetimes

| Variable / object | Where | When its lifetime ends |
|---|---|---|
| `a`, `b`, `n` (in `main`) | stack | When `main()` returns |
| `n`, `i`, `arr` (in `make_numbers`) | stack | When `make_numbers()` returns (Stage 4) |
| the 5-`int` array | heap | When `free(a)` is called (Stage 6) |
| the address value `0x5000` in `a` and `b` | stack | The variables last until `main()` returns, but the value is **invalid to dereference after Stage 6** |

Two different mismatches:

- **Stage 4:** arr dies but the array survives, because the pointer's lifetime ended before its target's.
- **Stage 6:** the array dies but a and b survive, because the target's lifetime ended before the pointers'. This is what makes them dangle.

## 5. AI Explanation Review and Correction

**Error 3.** The AI said b[2] "may not still print 22" without actually running the code. This claim was unverified and vague in saying "may not", as you can't check or reproduce a claim like that.
**Correction:** it printed -362700106 instead of 22. The value is unpredictable and can differ between runs.
