# Memory Maps Analysis

## 1. Stack Example
- Each function call creates a new stack frame.
- Local variables are stored in the stack.
- Recursion creates multiple stack frames.
- Each frame has its own local variables.
- Stack memory is automatically released when the function returns.

## 2. Heap Example
- Memory is allocated using malloc().
- Alice and Bob are allocated dynamically.
- Bob's name and structure are freed correctly.
- Alice's structure is freed, but Alice's name is not.
- This causes a memory leak.

## 3. Aliasing Example
- Pointers a and b point to the same heap allocation.
- free(a) releases the allocated memory.
- Pointer b becomes a dangling pointer.
- Accessing b after free causes use-after-free.
- Both pointers reference the same memory address.

## 4. Crash Example
- allocate_numbers(0) returns NULL.
- nums receives NULL.
- Accessing nums[0] causes a segmentation fault.
- The program attempts to access invalid memory.

## Conclusion
The experiments demonstrate stack frames, dynamic memory allocation,
memory leaks, pointer aliasing, dangling pointers, use-after-free,
and segmentation faults.
