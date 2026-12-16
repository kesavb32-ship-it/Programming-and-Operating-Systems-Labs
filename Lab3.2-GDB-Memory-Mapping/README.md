# Lab 3.2: Mapping Process Runtime Topography Using GDB

This lab uses the GNU Debugger (GDB) to find where the BSS, heap and stack live in a running process, and to read raw memory with `x`.

Run on Linux (Ubuntu, x86-64, gcc 13, GDB 15). Addresses depend on your machine. GDB turns off ASLR (address randomization) by default, which is why the addresses below are the same every time (`0x5555...` and `0x7fffffff...`) and differ from a normal run.

## Files

| File | Purpose |
|---|---|
| `demo.c` | Listing 1: a program with a BSS variable, a stack variable and a heap variable |
| `gdb_commands.gdb` | All the GDB commands of this lab in one script |

To repeat the whole session at once:

```bash
gcc -g demo.c -o demo
gdb -batch -x gdb_commands.gdb ./demo
```

## Task A: build with debugging symbols

```bash
gcc -g demo.c -o demo
./demo
```

The `-g` flag stores symbol names and source line numbers in the executable so GDB can show them.

## Task B: breakpoint and run

```
gdb ./demo
(gdb) break 23
(gdb) run
```

```
Breakpoint 1 at 0x1277: file demo.c, line 24.

Breakpoint 1, main () at demo.c:24
24	    printf("Ready for GDB inspection!\n");
```

Line 23 of `demo.c` is a comment, so GDB moves the breakpoint to the next line with code, line 24. At that point the heap allocation and the local variable already exist.

## Task C: the static BSS segment

```
(gdb) info files
```

```
Symbols from "demo".
Native process:
	Using the running image of child process 588.
	While running this, GDB does not access memory from...
Local exec file:
	`demo', file type elf64-x86-64.
	Entry point: 0x5555555550e0
	...
	0x00005555555550e0 - 0x00005555555552ad is .text
	0x0000555555558000 - 0x0000555555558010 is .data
	0x0000555555558010 - 0x0000555555558018 is .bss
```

The `.bss` row of the executable is `0x555555558010 - 0x555555558018`. Now ask for the address of the global variable:

```
(gdb) print &bss_global_var
$1 = (int *) 0x555555558014 <bss_global_var>
```

`0x555555558014` is inside the range `0x555555558010` to `0x555555558018`, so `bss_global_var` lives in the BSS segment.

### `readelf -l demo` (program headers)

```
readelf -l demo
```

```
  Type           Offset   VirtAddr           PhysAddr           FileSiz  MemSiz   Flg Align
  LOAD           0x002d98 0x0000000000003d98 0x0000000000003d98 0x000278 0x000280 RW  0x1000
  GNU_STACK      0x000000 0x0000000000000000 0x0000000000000000 0x000000 0x000000 RW  0x10
```

(Trimmed to the lines that matter here.) The read-write LOAD segment holds `.data` and `.bss` (the "Section to Segment mapping" lists `.data .bss` together in segment 05). Its `MemSiz` (0x280) is larger than its `FileSiz` (0x278) by 8 bytes. Those 8 bytes are the `.bss`, which takes space in memory but not in the file, and 8 is exactly the size of the `.bss` range from `info files` (`0x...010` to `0x...018`). The addresses in `readelf` are relative to the load base. The program is loaded at `0x555555554000` (the first row of the mappings in Task D), so the end of this segment, `0x3d98 + 0x280 = 0x4018`, becomes `0x555555558018` at runtime, which is exactly the end of `.bss` in GDB. `GNU_STACK` has flags `RW`, so the stack is not executable.

## Task D: kernel memory map

```
(gdb) info proc mappings
```

```
process 588
Mapped address spaces:

          Start Addr           End Addr       Size     Offset  Perms  objfile
      0x555555554000     0x555555555000     0x1000        0x0  r--p   demo
      0x555555555000     0x555555556000     0x1000     0x1000  r-xp   demo
      0x555555556000     0x555555557000     0x1000     0x2000  r--p   demo
      0x555555557000     0x555555558000     0x1000     0x2000  r--p   demo
      0x555555558000     0x555555559000     0x1000     0x3000  rw-p   demo
      0x555555559000     0x55555557a000    0x21000        0x0  rw-p   [heap]
      0x7ffffffd9000     0x7ffffffff000    0x26000        0x0  rw-p   [stack]
```

(Trimmed to the program, `[heap]` and `[stack]` rows. The full output also lists libc, the dynamic linker and other regions.)

### Address table

| Region | Start address | End address | Size |
|---|---|---|---|
| `.bss` | `0x555555558010` | `0x555555558018` | 8 bytes |
| `[heap]` | `0x555555559000` | `0x55555557a000` | `0x21000` (132 KiB) |
| `[stack]` | `0x7ffffffd9000` | `0x7ffffffff000` | `0x26000` (152 KiB) |

## Task E: stack and heap values

```
(gdb) print stack_local_var
(gdb) print &stack_local_var
(gdb) x/4wx $sp
(gdb) print heap_ptr
(gdb) x/1wd heap_ptr
```

```
$2 = 42
$3 = (int *) 0x7fffffff8a3c
0x7fffffff8a30:	0x00000000	0x00000000	0xf7fe5ae0	0x0000002a

$4 = (int *) 0x5555555592a0
0x5555555592a0:	99
```

- `stack_local_var` is 42, and its address `0x7fffffff8a3c` is inside the `[stack]` range.
- `x/4wx $sp` shows 4 words starting at the stack pointer, `0x7fffffff8a30`. The fourth word, at `0x7fffffff8a3c` (that is `$sp + 12`), is `0x0000002a` = 42, which is `stack_local_var` itself.
- `heap_ptr` is `0x5555555592a0`, inside the `[heap]` range, and the value stored there is 99.

Finally `continue` lets the program finish and `quit` leaves GDB:

```
[Inferior 1 (process 588) exited normally]
```

## Deliverable: what does `x/1wd` mean?

`x` means "examine memory". The text after the slash gives three settings:

| Part | Meaning | In `x/1wd heap_ptr` |
|---|---|---|
| `1` | Count: how many units to display | show 1 unit |
| `w` | Unit size: `b` = 1 byte, `h` = 2 bytes, `w` = 4 bytes (word), `g` = 8 bytes | each unit is a 4-byte word, the size of an `int` |
| `d` | Format: `d` = signed decimal (`x` = hex, `o` = octal, `c` = char, `s` = string, `i` = instruction) | print it as a decimal number |

So `x/1wd heap_ptr` tells GDB to read one 4-byte word at the address stored in `heap_ptr` and display it as a decimal number. The result is `99`.

## Post-lab questions

### 1. Do the stack and the heap move toward each other?

Take the recorded addresses. The heap ends at `H_end = 0x55555557a000` and grows toward higher addresses. The stack starts at `S_start = 0x7ffffffd9000` and grows toward lower addresses. The free gap between them is

```
G = S_start - H_end = 0x7ffffffd9000 - 0x55555557a000 = 0x2aaaaaa5f000
  = 46,912,495,808,512 bytes (about 42.7 TiB)
```

Suppose the heap expands by `a` bytes (for example with `malloc`, which raises the heap end) and the stack expands by `b` bytes (deeper function calls). Then

```
H_end'   = H_end + a        (heap: addresses increase)
S_start' = S_start - b      (stack: addresses decrease)

G' = S_start' - H_end' = (S_start - b) - (H_end + a) = G - (a + b)
```

Since `a >= 0` and `b >= 0`, `G' <= G`, and `G'` is strictly smaller whenever either region grows. The gap shrinks by exactly the total growth, so the two regions move toward each other. They would collide only when `a + b = G`. For example, if the heap grew by 1 MiB (1,048,576 bytes) and the stack by its default limit of 8 MiB (8,388,608 bytes), the gap would drop by 9,437,184 bytes, which is tiny compared with `G`. That is why a 64-bit process is far from running out of room in practice.

### 2. Same program in two terminals: same addresses or different?

The addresses are *virtual* addresses. Every process gets its own private virtual address space, and the kernel's page tables map each process's virtual pages to different physical memory frames, so two processes never interfere even if they use the same virtual address.

Which addresses you see depends on ASLR (address space layout randomization). I tested it:

```
Normal runs (ASLR on), two runs of ./demo:
  BSS (Global): 0x55ff5a795014   Stack (Local): 0x7ffd65c1fcdc   Heap (Dynamic): 0x55ff6f1942a0
  BSS (Global): 0x55b80e036014   Stack (Local): 0x7ffc90015efc   Heap (Dynamic): 0x55b8476f72a0

ASLR switched off (setarch -R), two runs:
  BSS (Global): 0x555555558014   Stack (Local): 0x7fffffff8b7c   Heap (Dynamic): 0x5555555592a0
  BSS (Global): 0x555555558014   Stack (Local): 0x7fffffff8b7c   Heap (Dynamic): 0x5555555592a0
```

- **With ASLR on (the default):** each run, in either terminal, shows different addresses, because the kernel randomizes the program base, heap and stack start for each new process. This makes memory attacks harder.
- **With ASLR off:** both programs show the same addresses (I also ran two at the same time and got the same stack address in both). That still does not mean they share memory: the same virtual address in each process points to a different physical location, and one process cannot read or change the other's variables. This is process isolation, enforced by virtual memory.
