# Lab 5: Classification of C Functions by Arguments and Return Values

C functions fall into four types, based on whether they take arguments and whether they return a value.

| File | Type | Signature | Expected output |
|---|---|---|---|
| `type1.c` | No arguments, no return | `void print_something(void)` | `No arguments and No return!` |
| `type2.c` | No arguments, with return | `int get_fixed_number(void)` | `Got: 42` |
| `type3.c` | With arguments, no return | `void print_sum(int a, int b)` | `Sum is: 8` |
| `type4.c` | With arguments, with return | `int add(int a, int b)` | `Result: 8` |

## Compile and run

```bash
gcc type1.c -o type1 && ./type1
```

Repeat for `type2` to `type4`.

## Key observations

- `void` as a return type means no value is sent back to the caller.
- `(void)` as a parameter list means no data is passed in.
- `return` passes a value back and exits the function immediately.
- C passes arguments by value, so a function works on copies.
