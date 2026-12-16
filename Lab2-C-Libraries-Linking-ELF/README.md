# Lab 2: C Libraries, Linking, and ELF Executable Structure

This lab shows how a C program links to the C Standard Library (libc), where the headers and compiled libraries live, the difference between static and dynamic linking, and how to inspect an ELF executable with `readelf` and `ldd`.

Run on Linux (Ubuntu, x86-64, gcc). The PID, time and addresses will differ on your machine.

## Files

| File | Purpose |
|---|---|
| `procinfo.c` | Prints the process ID, parent process ID and current time using libc functions (`getpid`, `getppid`, `time`, `localtime`, `printf`, `asctime`) |

## 1. Compile and run

```bash
gcc procinfo.c -o procinfo_dynamic
./procinfo_dynamic
```

```
=== Process Information ===
My Process ID (PID): 481
Parent Process ID: 480
Current Time: Wed Dec 16 15:13:42 2026
Executable Path: /proc/self/exe
```

## 2. Where libc lives

Headers (declarations only, no machine code):

```bash
ls /usr/include/stdio.h /usr/include/unistd.h
grep "extern int printf" /usr/include/stdio.h
grep "getpid (void)" /usr/include/unistd.h
```

```
/usr/include/stdio.h
/usr/include/unistd.h
extern int printf (const char *__restrict __format, ...);
extern __pid_t getpid (void) __THROW;
```

Compiled libraries (the actual machine code):

```bash
ls /lib/x86_64-linux-gnu/libc.so* /usr/lib/x86_64-linux-gnu/libc.a
```

```
/lib/x86_64-linux-gnu/libc.so
/lib/x86_64-linux-gnu/libc.so.6
/usr/lib/x86_64-linux-gnu/libc.a
```

## 3. Static vs dynamic linking

```bash
gcc -static procinfo.c -o procinfo_static
gcc procinfo.c -o procinfo_dynamic
ls -lh procinfo_static procinfo_dynamic
```

```
-rwxr-xr-x root root 16K procinfo_dynamic
-rwxr-xr-x root root 922K procinfo_static
```

The static binary is much larger because it contains a copy of the libc code it uses.

## 4. Inspecting the ELF file

ELF header (`readelf -h procinfo_dynamic`):

```
  Magic:   7f 45 4c 46 02 01 01 00 00 00 00 00 00 00 00 00 
  Class:                             ELF64
  Data:                              2's complement, little endian
  Version:                           1 (current)
  OS/ABI:                            UNIX - System V
  ABI Version:                       0
  Type:                              DYN (Position-Independent Executable file)
  Machine:                           Advanced Micro Devices X86-64
  Version:                           0x1
  Entry point address:               0x1140
  Start of program headers:          64 (bytes into file)
```

Program headers (`readelf -lW procinfo_dynamic`, trimmed to the key lines):

```
  Type           Offset   VirtAddr           PhysAddr           FileSiz  MemSiz   Flg Align
  PHDR           0x000040 0x0000000000000040 0x0000000000000040 0x0002d8 0x0002d8 R   0x8
  INTERP         0x000318 0x0000000000000318 0x0000000000000318 0x00001c 0x00001c R   0x1
  LOAD           0x000000 0x0000000000000000 0x0000000000000000 0x0007d8 0x0007d8 R   0x1000
  LOAD           0x001000 0x0000000000001000 0x0000000000001000 0x00030d 0x00030d R E 0x1000
  LOAD           0x002000 0x0000000000002000 0x0000000000002000 0x00016c 0x00016c R   0x1000
  LOAD           0x002d80 0x0000000000003d80 0x0000000000003d80 0x000290 0x000298 RW  0x1000
  DYNAMIC        0x002d90 0x0000000000003d90 0x0000000000003d90 0x0001f0 0x0001f0 RW  0x8
  GNU_STACK      0x000000 0x0000000000000000 0x0000000000000000 0x000000 0x000000 RW  0x10
```

Dynamic section (`readelf -d procinfo_dynamic`, first entries): `NEEDED` lists `libc.so.6`.

```
Dynamic section at offset 0x2d90 contains 27 entries:
  Tag        Type                         Name/Value
 0x0000000000000001 (NEEDED)             Shared library: [libc.so.6]
 0x000000000000000c (INIT)               0x1000
```

## 5. Tracing dependencies with ldd

```bash
ldd procinfo_dynamic
ldd procinfo_static
```

```
	linux-vdso.so.1 (0x00007f678ba80000)
	libc.so.6 => /lib/x86_64-linux-gnu/libc.so.6 (0x00007f678b800000)
	/lib64/ld-linux-x86-64.so.2 (0x00007f678ba82000)
```

```
	not a dynamic executable
```

## Knowledge check

**1. What is the difference between a C header file and a shared library?**

A header file (`.h`, in `/usr/include/`) contains only declarations: function prototypes, macros, types and structures. The compiler uses it at compile time to know what functions exist and how to call them, but it holds no executable code. A shared library (`.so`, in `/lib/` or `/usr/lib/`) holds the compiled machine code of those functions and is loaded into memory at run time by the dynamic linker.

**2. What are static and dynamic linking?**

In static linking (`gcc -static`) the linker copies the needed code from `.a` archives into the executable at compile time. The result is self-contained but large, and updating a library means recompiling. In dynamic linking the executable only records which `.so` files it needs (the `NEEDED` entries), and the dynamic linker loads them at run time. The result is small and the library code is shared in RAM, but the program fails to start if a required `.so` is missing.

**3. What is the ELF header, and which commands check it?**

The ELF header is the structure at the start of every ELF file. It holds the magic bytes `7f 45 4c 46` (".ELF"), the class (32 or 64-bit), byte order, file type (EXEC or DYN), target machine (CPU architecture), entry point address and the location of the program headers. Commands:

```bash
readelf -h procinfo_dynamic    # ELF header
readelf -l procinfo_dynamic    # program headers (segments, INTERP, GNU_STACK)
readelf -d procinfo_dynamic    # dynamic section (NEEDED libraries)
file procinfo_dynamic          # one-line summary
```

**5. Documentation pushed to GitHub:** this folder.
