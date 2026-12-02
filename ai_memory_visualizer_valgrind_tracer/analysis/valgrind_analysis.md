# Valgrind Analysis

## 1. Introduction

This analysis examines memory behavior in four C programs using Valgrind Memcheck. The goal is to connect runtime errors with actual memory operations and object lifetimes.

## 2. Programs Tested

The following programs were tested:

- aliasing_example
- heap_example
- stack_example
- crash_example

## 3. Valgrind Findings

### 3.1 aliasing_example

**Result:** 3 errors from 3 contexts.

**Error Type:** Use-After-Free (Invalid Read and Invalid Write).

**Memory Object:** An allocated integer array containing 5 integers (20 bytes).

**Cause:**

The pointer `b` is assigned the same address as `a`:

```c
b = a;
```

Both pointers refer to the same heap allocation. When `free(a)` is executed, the allocated memory is released, making both pointers dangling.

The subsequent operations `b[2]`, `b[3] = 1234`, and reading `b[3]` access freed memory.

**Memory Lifetime Analysis:**

The array's lifetime ends at `free(a)`. Pointer `b` does not keep the allocation alive. Accessing it afterward causes undefined behavior.

### 3.2 heap_example

**Result:** 1 error. Definitely lost: 6 bytes in 1 block.

**Error Type:** Memory Leak due to lost ownership.

**Memory Object:** The dynamically allocated string `"Alice"`.

**Cause:**

The function `person_new()` allocates memory separately for the Person structure and its name.

When `person_free_partial(alice)` executes, it only frees the Person structure:

```c
free(p);
```

It does not free `p->name` first. Consequently, the pointer to the allocated string is lost when the structure is released.

**Memory Lifetime Analysis:**

The name allocation remains active after the Person structure is freed. Since no pointer can reach the allocation afterward, Valgrind reports 6 bytes as definitely lost.

### 3.3 stack_example

**Result:** 0 errors from 0 contexts.

**Error Type:** No memory errors detected.

**Memory Objects:** Local variables `local_int`, `local_buf`, and `marker`.

**Cause:**

The program uses recursive function calls. Each call creates its own stack frame containing local variables.

When each function returns, its stack frame is automatically released.

**Memory Lifetime Analysis:**

The local variables remain valid during their function execution. Their lifetimes end when their respective functions return. No invalid memory access was detected.

### 3.4 crash_example

**Result:** 1 error from 1 context.

**Error Type:** Invalid Write (NULL Pointer Dereference).

**Memory Object:** The integer array referenced by `nums`.

**Cause:**

The variable `n` is initialized to zero. The function `allocate_numbers(0)` returns `NULL` because of this condition:

```c
if (n <= 0)
    return NULL;
```

The program then attempts to write:

```c
nums[0] = 42;
```

Since `nums` is NULL, the write targets address `0x0`, causing an invalid memory access and SIGSEGV.

**Memory Lifetime Analysis:**

No array allocation takes place. Therefore, `nums` does not point to a valid memory object. The program attempts to access memory that was never allocated.

The 1,024 bytes reported as still reachable belong to the C standard library's output buffering and are not evidence of a definite application memory leak.

## 4. AI Explanation Verification

AI explanations were treated as initial suggestions and checked against the source code and Valgrind output.

**Example of an Incorrect AI Interpretation:**

An AI explanation might classify the 1,024 bytes reported in `crash_example` as a memory leak caused by the application.

This interpretation is incorrect.

Valgrind classifies these bytes as `still reachable`, not `definitely lost`. The allocation originates from the C standard library's output buffering functions, as shown by the stack trace involving `_IO_file_doallocate` and `puts`.

Therefore, this report does not demonstrate a definite memory leak in the application.

## 5. Comparison with Memory Maps

- `aliasing_example`: Confirms that two pointers can reference the same heap allocation and that freeing one makes the other dangling.
- `heap_example`: Confirms that freeing a structure does not automatically free separately allocated memory referenced by its fields.
- `stack_example`: Confirms that recursive calls create separate stack frames with independent local variables.
- `crash_example`: Confirms that a NULL pointer does not reference a valid allocated memory object.

## 6. Conclusion

Valgrind provided runtime evidence of three important memory problems: use-after-free, memory leakage due to lost ownership, and invalid access through a NULL pointer.

The stack example demonstrated correct stack memory lifetime behavior.

These results show that understanding pointer ownership, allocation, deallocation, and memory lifetime is essential for writing safe C programs.
