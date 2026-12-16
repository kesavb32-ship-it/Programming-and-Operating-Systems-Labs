# Lab 3.3: Data Types and OS Memory Management

This lab observes how big each C data type is on the system and where variables live in a process's virtual memory (Data, BSS, Heap and Stack segments).

Run on Linux (Ubuntu, x86-64, gcc). Addresses change on every run because of ASLR (address space layout randomization), so your numbers will differ.

## Files

| File | Purpose |
|---|---|
| `sizes.c` | Listing 1: prints the size of basic data types |
| `addresses.c` | Listing 2: prints the addresses of variables in each segment |
| `pointer_heap.c` | Listing 3: a pointer on the stack that points to heap memory |
| `exercise1_sizeof.c` | Exercise 1: sizes of `char`, `int`, `float`, `double`, `long`, `unsigned int`, `long long` |
| `exercise2_segments.c` | Exercise 2: addresses of Data, BSS, Stack and Heap variables and the stack-heap difference |

Compile any of them with:

```bash
gcc -Wall file.c -o file
./file
```

## Listing 1: data type sizes (`sizes.c`)

```
=== Data Type Sizes on This System ===

char: 1 bytes
int: 4 bytes
float: 4 bytes
double: 8 bytes
long: 8 bytes
pointer: 8 bytes
```

## Listing 2: variable addresses (`addresses.c`)

```
.......Variable Addresses.......

global_var: 0x5635a9a89010 (Data/BSS)
bss_var: 0x5635a9a8901c (Data/BSS)
local_var: 0x7ffcf2dfd07c (Stack)
local_static: 0x5635a9a89014 (Data/BSS)
heap_var ptr: 0x7ffcf2dfd080 (Stack - pointer)
*heap_var: 0x5635c119a2a0 (Heap - data)
```

## Listing 3: pointer on the stack, data on the heap (`pointer_heap.c`)

```
Address of pointer (STACK): 0x7fffbf1d3b10
Address of data (HEAP): 0x555ab24992a0
Value stored: 30
```

The pointer variable `forheap` lives on the stack (high address `0x7ffd...`), while the `int` it points to was allocated with `malloc` and lives on the heap (a lower address).

## Exercise 1: data type size exploration (`exercise1_sizeof.c`)

```
=== Data Type Sizes (exercise 1) ===

char:          1 bytes
int:           4 bytes
float:         4 bytes
double:        8 bytes
long:          8 bytes
unsigned int:  4 bytes
long long:     8 bytes
```

Comparison with Table I (64-bit column):

| Data type | Table I (64-bit) | This system |
|---|---|---|
| char | 1 byte | 1 byte |
| int | 4 bytes | 4 bytes |
| long | 8 bytes | 8 bytes |
| long long | 8 bytes | 8 bytes |
| float | 4 bytes | 4 bytes |
| double | 8 bytes | 8 bytes |
| pointer | 8 bytes | 8 bytes |

All sizes match the table. `unsigned int` has the same size as `int` (4 bytes).

**Why might `sizeof(long)` differ between 32-bit and 64-bit systems?**
The C standard only requires `long` to be at least 32 bits, so each platform picks the size that fits its data model. On 32-bit systems `long` is 4 bytes, the same as `int` and a pointer, while on 64-bit Linux and macOS it is 8 bytes so that it can hold a 64-bit address or a large file offset. (On 64-bit Windows `long` stays at 4 bytes.)

## Exercise 2: memory segment address mapping (`exercise2_segments.c`)

```
=== Memory Segment Addresses ===

global_init   (Data):  0x5570d171b010
global_uninit (BSS):   0x5570d171b018
heap data     (Heap):  0x5570f1d5a2a0
local_var     (Stack): 0x7ffecb962454

Stack - Heap difference: 46788732027316 bytes (0x2a8dd9c081b4)
```

| Variable | Segment |
|---|---|
| `global_init` (initialized global) | Data |
| `global_uninit` (uninitialized global) | BSS |
| `local_var` | Stack |
| `heap_var` data (from `malloc`) | Heap |

Compiled without PIE (`gcc -no-pie exercise2_segments.c`), the Data and BSS addresses are low, like the `0x404...` in the lab notes:

```
=== Memory Segment Addresses ===

global_init   (Data):  0x404038
global_uninit (BSS):   0x404040
heap data     (Heap):  0x21f622a0
local_var     (Stack): 0x7fff825e0d14

Stack - Heap difference: 140734810810996 bytes (0x7fff6067ea74)
```

**What was observed:**
The stack has the highest addresses (`0x7ffd...`), and the Data and BSS segments have the lowest (`0x55...` in a default build, `0x404...` with `-no-pie`), with the heap in between. Data and BSS sit right next to each other, as the initialized and uninitialized globals are stored one after the other. The difference between the stack and heap addresses is printed in the last line of the output: it is a huge gap (tens of terabytes), which is unused virtual address space that lets the heap grow upward and the stack grow downward without colliding.
