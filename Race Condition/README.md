## Question 1: Bank Account Race Condition

### What the program does

1. A global variable `bank_balance` starts at 1000.
2. Thread A (depositor) adds 10 to the balance 100,000 times.
3. Thread B (withdrawer) subtracts 10 from the balance 100,000 times.
4. `main()` waits for both threads with `pthread_join()` and then prints the final balance.

### What we expected

The deposits and withdrawals cancel out, so the final balance should be exactly 1000.

### What we saw

The program printed `Final balance: 306840`. This is far from 1000.

### Why this happens

Adding to `bank_balance` is not one step. The CPU reads the value, changes it, and writes it back. If the OS switches threads in the middle of this, one thread can overwrite the other's update. Some updates get lost, so the final number is wrong.

## Question 2: Shared Log Buffer Corruption

### What the program does

1. A global array `log_buffer[50]` and a global integer `log_index` start at 0.
2. Three threads (IDs '1', '2', '3') each write their ID into the buffer.
3. For each write, a thread reads `log_index`, writes its ID at that position, and then increases `log_index`.
4. `main()` waits for all threads and then prints the buffer and the final `log_index`.

Note: my code runs each thread 1000 times and adds a small sleep (`usleep(100)`) so the race is easier to see. The lab sheet asks for 5 times per thread. The idea is the same.

### What we expected

The final index should be the total number of writes (3 threads × 1000 = 3000 with my code). The buffer should have a clean sequence of IDs.

### What we saw

- The output showed `Log buffer: 111111111111111111111111111111133333311133333333333333` with some strange characters at the end.
- The final index was 1002, not 3000.

### Why this happens

Two threads can read the same `log_index` value before either one increases it. They then write to the same slot, so one entry is lost. Some entries are also lost in the index count. Since `log_index` went past 49, the program also wrote outside the 50-character array. That is why strange characters show up at the end.

## Discussion Questions

### 1. Why would these race conditions NOT happen with fork()?

With `fork()`, the operating system creates a new process with its own separate memory. The child gets a copy of the parent's variables, so `bank_balance` in the child is a different variable from `bank_balance` in the parent. When the child changes its copy, the parent does not see the change, and the two processes never touch the same memory location.

Threads are different. Threads run inside the same process, so they share the same data section, code, and OS resources. Both threads see and change the same `bank_balance` and `log_buffer`. This sharing causes the race conditions. This matches the memory isolation idea from Lecture 9: processes have separate address spaces, but threads do not.

### 2. Steps of bank_balance++ and how a context switch causes the error

The line `bank_balance++` is really three steps:

1. Read: load the value of `bank_balance` from memory into a register.
2. Modify: add 1 to the value in the register.
3. Write: store the register value back into `bank_balance` in memory.

Here is an example of how a context switch breaks this:

- Thread A reads 1000 into its register and then gets paused by the OS.
- Thread B reads 1000, adds (or subtracts) its amount, and writes the result to memory.
- Thread A starts again. It still has the old value (1000) in its register, so it adds its amount to 1000 and writes that back.
- Thread B's update is overwritten, so the change is lost.

### Registers and threads

There is a correction to the question's wording. Lecture 13 says threads share the data section, code section, and OS resources. Registers are NOT shared. Each thread has its own set of registers, which the OS saves and restores on every context switch.
