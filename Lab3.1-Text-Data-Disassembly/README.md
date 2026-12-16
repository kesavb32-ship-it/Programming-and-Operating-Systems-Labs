# Lab 3.1: Auditing of Text and Initialized Data Segments via Disassembly

This lab uses GDB to locate the `.text`, `.rodata` and `.data` sections of a running program, to read a global variable and a string constant straight from memory, and to disassemble a function into machine code.

Run on Linux (Ubuntu, x86-64, gcc 13, GDB 15). The lab sheet's sample trace comes from an ARM64 (AArch64) machine, so its addresses (`0xaaaa...`) differ from the x86-64 addresses here (`0x5555...`). GDB turns off ASLR by default, so the addresses are the same on every GDB run.

## Files

| File | Purpose |
|---|---|
| `demo2.c` | Listing 1: a program with a `.data` variable, a `.rodata` string and a `.text` function |
| `gdb_commands.gdb` | All GDB commands of this lab in one script, plus two extra commands (`x/4xb` and `disassemble /r`) |

To repeat the whole session at once:

```bash
gcc -g demo2.c -o demo2
gdb -batch -x gdb_commands.gdb ./demo2
```

## Task A: build with debugging symbols

```bash
gcc -g demo2.c -o demo2
```

## Task B: breakpoint and run

```
gdb ./demo2
(gdb) break 22
(gdb) run
```

```
Breakpoint 1 at 0x11fe: file demo2.c, line 23.
[Thread debugging using libthread_db enabled]
Using host libthread_db library "/lib/x86_64-linux-gnu/libthread_db.so.1".
Addresses:
Data (Global Initialized): 0x555555558010
Text String (ROData): 0x555555556008
Text Code (Function): 0x555555555169
Executing within the text segment instruction block.

Breakpoint 1, main () at demo2.c:23
23	    printf("Ready for Text/Data segment inspection!\n");
```

### Verification questions for Task B

1. **Hardware architecture.** The trace line `Using host library "/lib/x86_64-linux-gnu/libthread_db.so.1"` names the architecture in its path: this run is **x86-64** (64-bit Intel/AMD). In the lab sheet's sample trace the path is `/lib/aarch64-linux-gnu/...`, so that machine was **AArch64 (64-bit ARM)**.
2. **Address of the initialized global variable:** `0x555555558010` (in the sheet's ARM sample: `0xaaaaaaac0010`).
3. **Data vs Text Code.** The data variable (`0x555555558010`) is higher than the function (`0x555555555169`), so the **Text code sits lower** in the address layout. The sample shows the same pattern: `0xaaaaaaaa07d8` (text) is below `0xaaaaaaac0010` (data).
4. **Why line 23 and not line 22?** Line 22 of `demo2.c` is only a comment (`// Breakpoint here to inspect text and data layers`), so it has no machine instructions to stop at. GDB moves the breakpoint to the next line that has code, which is line 23.

## Task C: section map

```
(gdb) info files
```

```
Symbols from "demo2".
Native process:
	Using the running image of child process 491.
	While running this, GDB does not access memory from...
Local exec file:
	`demo2', file type elf64-x86-64.
	Entry point: 0x555555555080
	...
	0x0000555555555080 - 0x0000555555555214 is .text
	0x0000555555556000 - 0x00005555555560e8 is .rodata
	0x0000555555558000 - 0x0000555555558020 is .data
	0x0000555555558020 - 0x0000555555558028 is .bss
```

(Trimmed to the header and the four sections that matter here.)

### Address matrix

| Section | Start address | End address | Size |
|---|---|---|---|
| `.text` | `0x555555555080` | `0x555555555214` | `0x194` |
| `.rodata` | `0x555555556000` | `0x5555555560e8` | `0xe8` |
| `.data` | `0x555555558000` | `0x555555558020` | `0x20` |
| `.bss` | `0x555555558020` | `0x555555558028` | `0x8` |

### Do the program's addresses fit inside these sections?

| Item | Address | Section range | Inside? |
|---|---|---|---|
| `check_execution` (function) | `0x555555555169` | `.text` `0x555555555080` to `0x555555555214` | Yes (offset `0xe9` from the start) |
| `text_string_literal` string | `0x555555556008` | `.rodata` `0x555555556000` to `0x5555555560e8` | Yes (offset `0x8`) |
| `data_global_var` | `0x555555558010` | `.data` `0x555555558000` to `0x555555558020` | Yes (offset `0x10`) |

### Verification questions for Task C

1. **What `elf64-x86-64` reveals.** The file type name encodes the platform. `elf64` means a 64-bit ELF file, so addresses and pointers are 8 bytes wide. The rest names the CPU architecture (`x86-64`). In the sheet's sample the name is `elf64-littleaarch64`, where `little` states the byte order directly (little-endian) and `aarch64` is the ARM 64-bit architecture. x86-64 is always little-endian, so its name does not repeat it (`readelf -h` confirms it: `2's complement, little endian`).
2. **`.text` bounds:** `0x555555555080` to `0x555555555214`. `check_execution` at `0x555555555169` falls inside, so the function's code lives in `.text`.
3. **`.rodata` bounds:** `0x555555556000` to `0x5555555560e8`. The string pointer `0x555555556008` satisfies `0x555555556000 <= 0x555555556008 < 0x5555555560e8`, so the string constant is in `.rodata`.
4. **`.data` bounds:** `0x555555558000` to `0x555555558020`. `data_global_var` at `0x555555558010` falls inside.
5. **`.data` vs `.bss`.** `.data` (`0x...8000` to `0x...8020`) comes first and `.bss` (`0x...8020` to `0x...8028`) directly after it, so **`.data` occupies the lower range**.

## Task D: initialized data in memory

```
(gdb) print &data_global_var
(gdb) x/wx &data_global_var
(gdb) print text_string_literal
(gdb) x/s text_string_literal
(gdb) print &text_string_literal
```

```
$1 = (int *) 0x555555558010 <data_global_var>
0x555555558010 <data_global_var>:	0x12345678
$2 = 0x555555556008 " Text_Segment_Verification"
0x555555556008:	" Text_Segment_Verification"
$3 = (const char **) 0x555555558018 <text_string_literal>
```

### Verification question for Task D

- `x/wx` prints one 4-byte word in hex: `0x12345678`, the same value as in the C source. GDB shows the word as a number, already converted using the CPU's byte order, so it hides how the bytes are stored.
- `x/s` reads the characters at the pointer until the terminating zero, and shows the string ` Text_Segment_Verification`, located at `0x555555556008` in `.rodata`.
- `print &text_string_literal` is `0x555555558018`, which is inside `.data`. So there are two different objects: the **pointer variable** lives in `.data`, while the **string it points to** lives in `.rodata`.

### Raw byte order (extra command)

```
(gdb) x/4xb &data_global_var
```

```
0x555555558010 <data_global_var>:	0x78	0x56	0x34	0x12
```

Source code order versus memory order for `0x12345678`:

| | Byte 1 | Byte 2 | Byte 3 | Byte 4 |
|---|---|---|---|---|
| Written in the C source (most significant first) | `12` | `34` | `56` | `78` |
| Stored in memory, lowest address first | `78` | `56` | `34` | `12` |

The bytes in memory appear in reverse order of how the number is written.

### Disassembly of `check_execution` (extra command)

```
(gdb) disassemble /r check_execution
```

```
Dump of assembler code for function check_execution:
   0x0000555555555169 <+0>:	f3 0f 1e fa        	endbr64
   0x000055555555516d <+4>:	55                 	push   %rbp
   0x000055555555516e <+5>:	48 89 e5           	mov    %rsp,%rbp
   0x0000555555555171 <+8>:	48 8d 05 b0 0e 00 00	lea    0xeb0(%rip),%rax        # 0x555555556028
   0x0000555555555178 <+15>:	48 89 c7           	mov    %rax,%rdi
   0x000055555555517b <+18>:	e8 e0 fe ff ff     	call   0x555555555060 <puts@plt>
   0x0000555555555180 <+23>:	90                 	nop
   0x0000555555555181 <+24>:	5d                 	pop    %rbp
   0x0000555555555182 <+25>:	c3                 	ret
End of assembler dump.
```

The hex bytes on the left are the machine opcodes, and the text on the right is the instruction they encode. For example `55` is `push %rbp`, `e8 ...` is a `call` and `c3` is `ret`. The function starts at `0x555555555169`, the same address the program printed for `&check_execution`. The `call` goes to `puts@plt` because the compiler replaced `printf` with the simpler `puts`, as the message has no format specifiers.

## Task E: finish

```
(gdb) continue
(gdb) quit
```

```
Ready for Text/Data segment inspection!
[Inferior 1 (process 491) exited normally]
```

## Post-lab questions

### 1. Little-endian or big-endian?

This system is **little-endian**. The C source writes the value as `0x12345678`, with the most significant byte `0x12` first. `x/4xb` shows memory from the lowest address upward as `78 56 34 12`, so the **least significant byte (`0x78`) is stored at the lowest address** (`0x555555558010`). That is the definition of little-endian. A big-endian system would show `12 34 56 78`. (`readelf -h` also reports `little endian`, and the sample ARM file type `elf64-littleaarch64` is little-endian too.)

### 2. Why separate `.text` from `.rodata` if both are read-only?

Being read-only is not the only permission. `readelf -lW demo2` shows the difference:

```
  LOAD  0x001000 ... 0x000221 0x000221 R E 0x1000     <- .text    (readable, executable)
  LOAD  0x002000 ... 0x0001f4 0x0001f4 R   0x1000     <- .rodata  (readable only)
  LOAD  0x002db0 ... 0x000270 0x000278 RW  0x1000     <- .data/.bss (readable, writable)
```

- **Different permissions need different pages.** The OS sets permissions per memory page. `.text` must be executable (`R E`), while `.rodata` must not be (`R`). If constants shared a page with code, that page would have to be executable, and bytes of data could be run as instructions. Keeping `.rodata` non-executable follows the rule that memory should never be both writable and executable (W^X / NX bit) and gives each page the least privilege it needs.
- **Instruction cache vs data cache.** The CPU's first-level cache is normally split into an instruction cache (I-cache), filled when the CPU fetches code, and a data cache (D-cache), filled when it loads data such as strings. Code gets fetched sequentially through the I-cache, and constants are read through the D-cache. If strings sat between functions, they would take up I-cache lines without ever being executed and reduce its effectiveness; grouping code together and data together improves locality in each cache. On some CPUs (for example ARM) the two caches are not automatically kept coherent, which is another reason to keep code and data apart.
- **Sharing.** The read-only code pages can be shared by all processes running the same program, as they never change.

(The lab sheet's second question was cut off after "memory ..." in the copy I received, so this answer covers instruction and data caches and memory protection.)
