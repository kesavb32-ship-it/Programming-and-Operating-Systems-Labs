# Programming and Operating Systems Labs

Practical Linux operating-systems labs written in C. The labs cover how a C program is built and linked, how its memory is laid out, how processes are created and managed, and how an OS represents a process internally.

## Contents

| Lab | Topic | Main ideas | Folder |
|---|---|---|---|
| Lab 2 | C libraries, linking and the ELF format | headers vs libraries, static vs dynamic linking, `readelf`, `ldd` | [Lab2-C-Libraries-Linking-ELF](Lab2-C-Libraries-Linking-ELF) |
| Lab 3 | Process lifecycle exercises (Tasks 2 to 5) | PID and PPID, exit codes, standard I/O, conditional execution | [Lab-3](Lab-3) |
| Lab 3.1 | Text and data segments via disassembly | `.text`, `.rodata`, `.data`, byte order, `disassemble` | [Lab3.1-Text-Data-Disassembly](Lab3.1-Text-Data-Disassembly) |
| Lab 3.2 | Mapping process memory with GDB | `.bss`, heap, stack, `info proc mappings`, `x` command | [Lab3.2-GDB-Memory-Mapping](Lab3.2-GDB-Memory-Mapping) |
| Lab 3.3 | Data types and OS memory management | `sizeof`, memory segments, variable addresses | [Lab3.3-Data-Types-Memory](Lab3.3-Data-Types-Memory) |
| Lab 5 | Classification of C functions | arguments and return values, pass by value | [Lab5-Function-Types](Lab5-Function-Types) |
| Lab 6 | Process creation and synchronization | `fork()`, `wait()`, scheduler ordering | [Lab6-Process-Creation](Lab6-Process-Creation) |
| Lab 7 | Process Control Block (PCB) table | structs, padding and alignment, context switching | [Lab7-PCB-Table](Lab7-PCB-Table) |

## Repository structure

```
Programming-and-Operating-Systems-Labs/
├── Lab2-C-Libraries-Linking-ELF/     procinfo.c, README.md
├── Lab-3/                            Tasks 2 to 5
├── Lab3.1-Text-Data-Disassembly/     demo2.c, gdb_commands.gdb, README.md
├── Lab3.2-GDB-Memory-Mapping/        demo.c, gdb_commands.gdb, README.md
├── Lab3.3-Data-Types-Memory/         sizes.c, addresses.c, pointer_heap.c,
│                                     exercise1_sizeof.c, exercise2_segments.c, README.md
├── Lab5-Function-Types/              type1.c to type4.c, README.md
├── Lab6-Process-Creation/            process_approach.c, README.md
├── Lab7-PCB-Table/                   pcb_table.c, pcb_size.c, README.md
└── README.md
```

Each lab folder has its own `README.md` with the commands, the program output and the answers to the lab questions.

## Requirements

- A Linux environment: Ubuntu or Debian, WSL on Windows, or a Linux container
- `gcc` and the standard C library headers
- `gdb` for Labs 3.1 and 3.2
- `readelf` and `ldd` for Lab 2 (part of `binutils` and `libc-bin`)

Install everything on Ubuntu or Debian:

```bash
sudo apt update
sudo apt install -y build-essential gdb
```

In a container where you are already `root`, leave out `sudo`.

`fork()` (Lab 6) is a POSIX call, so that lab does not build with native Windows compilers. Use Linux, macOS or WSL.

## Quick start

```bash
git clone https://github.com/kesavb32-ship-it/Programming-and-Operating-Systems-Labs.git
cd Programming-and-Operating-Systems-Labs/Lab5-Function-Types
gcc type1.c -o type1
./type1
```

Compile any other program the same way:

```bash
gcc -Wall file.c -o file
./file
```

The GDB labs need debugging symbols, so compile with `-g` and run the saved GDB script:

```bash
cd Lab3.2-GDB-Memory-Mapping
gcc -g demo.c -o demo
gdb -batch -x gdb_commands.gdb ./demo
```

## Lab notes

- **Lab 2** builds one program both statically (`gcc -static`) and dynamically, then compares the two with `readelf -h`, `readelf -l`, `readelf -d` and `ldd`.
- **Lab 3** holds the process lifecycle exercises (Tasks 2 to 5).
- **Lab 3.1** disassembles a function and shows that the integer `0x12345678` is stored as the bytes `78 56 34 12`, which means the machine is little-endian.
- **Lab 3.2** maps `.bss`, the heap and the stack of a running process and shows that the gap between heap and stack shrinks as either one grows.
- **Lab 3.3** prints the size of each data type and the addresses of variables in the data, BSS, heap and stack segments.
- **Lab 5** shows the four kinds of C function: with or without arguments, with or without a return value.
- **Lab 6** forks three child processes that run in parallel while the parent waits for them. The order of the children's output is decided by the scheduler.
- **Lab 7** models a Process Control Block as a C `struct` (32 bytes with padding) and a process table as an array of those structs.

## Notes

- Addresses and process IDs in the sample outputs come from one run on one machine. Yours will differ, because of address space layout randomization (ASLR) and different process numbers.
- GDB turns ASLR off by default, so addresses inside a GDB session are the same on every run.
