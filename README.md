# Linux Kernel Modules

Two loadable kernel modules (LKMs) written in C for a university Operating Systems course (COMP3080). The goal was to write code that runs *inside* the Linux kernel rather than as a normal user-space program — loading it at runtime with `insmod`, removing it with `rmmod`, and reading kernel-only data along the way.

Built and tested on Ubuntu 20.04 (kernel 5.4) in a VM.

## Background

A normal program runs in **user space** — sandboxed, with no direct access to hardware or kernel internals. A **kernel module** is code loaded directly into the running kernel, so for the duration it runs in **kernel space** with access to data structures and functions that user programs can't touch.

A module has no `main()`. Instead it registers an **init** function (called on load) and an **exit** function (called on unload). Output doesn't go to the terminal — it's written to the kernel log buffer with `printk()` and read back with `dmesg`.

## Step 1 — Basic module + reading kernel internals

`step1-simple-module/simple.c`

A minimal module that prints messages on load and unload, then extended to read values that only exist inside the kernel:

- `GOLDEN_RATIO_PRIME` — a kernel constant (`<linux/hash.h>`)
- `jiffies` and `HZ` — the kernel's internal timer tick count and tick rate (`<linux/jiffies.h>`, `<asm/param.h>`)
- `gcd(3300, 24)` — a call to a kernel library function (`<linux/gcd.h>`)

Because `jiffies` counts timer ticks and `HZ` is ticks per second, the difference in `jiffies` between load and unload divided by `HZ` gives the number of seconds the module was loaded.

## Step 2 — Walking the kernel process table

`step2-task-listing-module/listtasks.c`

A module whose init function iterates the kernel's linked list of every running process using the `for_each_process()` macro, printing each process's name (`task->comm`), PID (`task->pid`), and state (`task->state`).

The output was verified against the user-space `ps -el` command — same PIDs, same names, with the module printing the raw integer state code (e.g. `1`) where `ps` prints the human-readable letter (e.g. `S`). See `screenshots/` for the side-by-side.

## Build & run

Requires the kernel headers and build tools:

```
sudo apt install build-essential linux-headers-$(uname -r)
```

In either module's directory:

```
make
sudo insmod <module>.ko
dmesg              # view output
sudo rmmod <module>
```

## What I took away from it

- The user space / kernel space boundary and why it exists
- How modules hook into the kernel via `module_init` / `module_exit`
- `printk` / `dmesg` instead of `printf` / stdout
- Why kernel code must be compiled against the exact running kernel's headers
- Reading a core kernel data structure (the task list) directly and confirming it against standard tooling

## Note

This is guided coursework, not original research — the structure follows the *Operating System Concepts* (Silberschatz) project outlines. Header includes were adjusted for the 5.4 kernel (e.g. `for_each_process` now lives in `<linux/sched/signal.h>`).
