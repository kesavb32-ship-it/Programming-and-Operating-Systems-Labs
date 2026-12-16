# Lab 7: Sample OS Process Control Block (PCB) Table Using C Structures

A C `struct` is the equivalent of a Process Control Block (PCB), and an array of these structs represents the OS Process Table.

## Files

| File | Purpose |
|---|---|
| `pcb_table.c` | Defines `struct PCB` and prints a process table of three processes |
| `pcb_size.c` | Prints `sizeof(struct PCB)` and the offset of each field, to verify padding |

## Compile and run

```bash
gcc pcb_table.c -o pcb_table
./pcb_table
```

Expected output:

```
--- OS Kernel Process Table ---
PID | State | Program Counter | Burst
-------------------------------------
101 | X | 0x4000 | 50
102 | R | 0x5000 | 30
103 | W | 0x6000 | 80
```

Check the struct size and padding:

```bash
gcc pcb_size.c -o pcb_size
./pcb_size
```

```
sizeof(struct PCB)       = 32 bytes
offset of pid            = 0
offset of state          = 4
offset of pc             = 8
offset of cpu_registers  = 12
offset of burst_time     = 28
```

## Key observations

- The struct takes 32 bytes: 4 (pid) + 1 (state) + 3 padding + 4 (pc) + 16 (cpu_registers) + 4 (burst_time). The 3 padding bytes keep `pc` aligned to a 4-byte boundary.
- PID 101 is Running (`X`), PID 102 is Ready (`R`) and PID 103 is Waiting (`W`).
- A real kernel does not use a fixed array. Linux allocates a `task_struct` for each process dynamically and links them in a list.
