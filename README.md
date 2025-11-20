# Project: OS Design and Deploy - Syscall Lab
------------------------------------------------------------
# Purpose
- Brief explanation of the lab goal (e.g., add new system call(s) or modify syscall dispatch).
- State what you implemented in one line (replace placeholders below).

# What I implemented (replace with your actual items)
- Implemented syscall: <NAME> (syscall number: <N>) — description of behavior.
- Added user-space wrapper: <libname>/<wrapper.c>.
- Modified kernel files: <list kernel files changed>.
- Updated syscall table: <file path>.
- Added tests or example user programs: <test1.c>, <test2.c>.

# How the code works (high-level)
1. User program calls the user-space wrapper (e.g., my_syscall()).
2. The wrapper issues the appropriate trap/invoke (e.g., syscall instruction / int 0x80) with the assigned syscall number and arguments.
3. The kernel syscall dispatcher receives the trap and looks up the syscall number in the syscall table.
4. The kernel calls your implemented kernel function (e.g., sys_<name>) which performs the requested action and returns a value or sets errno.
5. The wrapper returns the result to the user program.

# Files changed / important locations (replace with actual paths)
- kernel/<file>.c        : Implementation of sys_<name>.
- arch/<arch>/syscall_table.S or include/syscall.h : Added syscall number and table entry.
- lib/<wrapper>.c        : User-space wrapper calling the syscall.
- tests/<test>.c         : Example programs to exercise the syscall.
- Makefile               : Build rules for kernel/user parts (if modified).

# Build and run
- Kernel build: describe how to build the kernel or module (commands).
  e.g., make -C /lib/modules/$(uname -r)/build M=$(PWD) modules
- User-space build: gcc -o test tests/test.c
- Run: sudo insmod my_module.ko (if module) && ./test

# Testing and expected output
- Describe test cases and expected outputs.
  e.g., ./test prints "Hello from syscall" and returns 0.

# Debugging tips
- Use printk() in kernel code to trace execution.
- Check dmesg for kernel messages: sudo dmesg | tail
- Verify syscall numbers don't conflict with existing ones.
- Use strace on user programs to see syscall invocation (if applicable).

# What to include in your submission
- Patch or diffs for modified kernel files.
- Source for user-space wrapper and tests.
- Exact syscall numbers and a short explanation for each implemented syscall.

# Notes
- Replace all <> placeholders with your actual implementation details.
- Keep the explanation concise and specific to your changes for grading.

End of file.
