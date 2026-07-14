# Producer-Consumer Implementations

Hey! This repository contains two different ways of solving the classic Producer-Consumer problem for my Operating Systems assignment.

## Directory Structure

The code is organized into two directories:

1. **`multithreaded/`**
   - Implemented using POSIX threads (`pthreads`).
   - Uses a mutex (`pthread_mutex_t`) and condition variables (`pthread_cond_t`) for synchronization.
   - Files: `main.c`, `queue.c`, `queue.h`.

2. **`multiprocess/`** (originally Question 33)
   - Implemented using multiple processes spawned via `fork()`.
   - Uses System V shared memory (`shmget`/`shmat`) and semaphores (`semget`/`semop`) for coordination.
   - Files: `main.c`, `buff.c`, `buff.h`.

---

## How to Build and Run

There's a root-level `Makefile` to make compiling and testing simple. Because the multiprocess version uses UNIX System V IPC headers (`sys/ipc.h`, `sys/shm.h`, etc.), you should compile and run these in a Linux environment (like WSL, a VM, or a Linux terminal).

### 1. Build everything
To compile both versions:
```bash
make
```

### 2. Build and run individual versions
* **Multithreaded Version:**
  ```bash
  make threads
  ./multithreaded/prod_cons_threads
  ```
  *(Or just run `make run-threads` to build and run automatically)*

* **Multiprocess Version:**
  ```bash
  make processes
  ./multiprocess/prod_cons_processes
  ```
  *(Or just run `make run-processes` to build and run automatically)*

### 3. Clean up build files
To clear out the compiled binaries and start fresh:
```bash
make clean
```

---

## Packaging for Submission

To package both implementations into a clean `.zip` archive named `producer_consumer.zip` (containing the source folders, Makefile, and this README):
```bash
make zip
```
*(If your terminal says `zip: command not found`, you can install it using `sudo apt install zip` on Debian/Ubuntu, or zip the files manually using your file manager).*
