# Lab 6: Process Creation, Execution and Synchronization

`process_approach.c` forks three child processes. Each child calculates a sum and exits, while the parent waits for all three with `wait(NULL)` before printing its final message.

## Compile and run (Linux, macOS or WSL)

`fork()` is a POSIX call, so this does not build with native Windows compilers.

```bash
gcc process_approach.c -o process_approach
./process_approach
```

## Expected output

The order of the three child lines can change between runs, because the CPU scheduler decides which process runs next. Only the parent's final line is guaranteed to come last.

```
[Parent Process] Forking children to perform parallel calculations...

[Child Process 1] Math: 10 + 5 = 15
[Child Process 2] Math: 50 + 25 = 75
[Child Process 3] Math: 100 + 200 = 300

[Parent Process] All children finished their work. Exiting.
```

## Key observations

- `fork()` returns 0 in the child, so each child enters its own `if` block.
- `return 0;` in a child ends it immediately, so it never forks further processes.
- The three `wait(NULL)` calls make the parent block until all children have exited.
