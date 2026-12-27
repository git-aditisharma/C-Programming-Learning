## Scenario 1: Mutex for the Bank Account

### What the program does

The program is the same as the Part 1 bank account. The only change is that each update to `bank_balance` is placed between `pthread_mutex_lock()` and `pthread_mutex_unlock()`. Only one thread can be inside this locked part at a time.

### What we expected

The final balance should be exactly 1000 every time the program runs.

### What we saw

```
Final Balance: [paste your output here]
```

### Why this works

The mutex allows only one thread to change the balance at a time. If the other thread wants the lock, it waits until the lock is released. Because no two threads update the balance at the same moment, no update is lost.

## Scenario 2: Semaphore for a Connection Pool

### What the program does

Five client threads each try to use a database. The semaphore starts with the value 3, so at most 3 clients can hold a connection at the same time. Each client holds its connection for 2 seconds (`sleep(2)`) and then releases it.

### What we expected

Clients 1, 2, and 3 get a connection right away. Clients 4 and 5 wait until one of the first three releases its connection. The whole program should take about 4 seconds: the first three run together for 2 seconds, and then clients 4 and 5 run together for another 2 seconds.

### What we saw

```
[paste your output here]
```

### Why this works

A semaphore is a counter. `sem_wait()` lowers the counter by 1, and `sem_post()` raises it by 1. When the counter is 0, the next thread that calls `sem_wait()` is put to sleep until another thread calls `sem_post()`.

## Discussion Questions

### 1. What happens if a thread locks a mutex and crashes before unlocking it?

The lock is never released. Any other thread that calls `pthread_mutex_lock()` on the same mutex waits forever, so the program freezes. This is a kind of deadlock, because the waiting threads can never continue. Normally a deadlock involves two or more threads waiting on each other, but the result here is the same: the program gets stuck.

### 2. Does adding a mutex increase or decrease parallelism?

A mutex decreases parallelism. The code inside the lock can run on only one thread at a time, even if the computer has several CPU cores. Other threads that want the lock have to wait. The code outside the lock can still run in parallel. The waiting threads are put to sleep by the OS, so they do not waste CPU time, but the CPU cores may sit idle while only one thread does the locked work. Too much locking therefore reduces CPU utilization and makes the program slower.

### 3. What is the difference between a mutex and a semaphore?

A mutex is a lock. Only one thread can hold it at a time, and the same thread must unlock it. A semaphore is a counter. It lets up to N threads enter at the same time, and any thread can call `sem_post()` to raise the counter.

If we replaced the semaphore in Scenario 2 with a mutex, only one client could use the database at a time. The 5 clients would run one after another, taking about 10 seconds in total (5 × 2 seconds). With the semaphore set to 3, they take about 4 seconds, because 3 clients run together first and the remaining 2 run after.

## Conclusion

This part showed two ways to fix shared data problems. The mutex in Scenario 1 made the bank account correct by letting only one thread update the balance at a time. The semaphore in Scenario 2 controlled how many clients could use a limited resource at the same time. A mutex is best when you need exclusive access to shared data, and a semaphore is best when you need to limit how many threads can use a resource together. Both tools add waiting, so they make programs safer but can slow them down. Good synchronization keeps the data correct while still allowing as much parallel work as possible.
