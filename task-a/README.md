# Task A: Memory Corruption Flaw and Fix

This folder has a small C program with a deliberate buffer overflow. It also has the exploit inputs, the evidence and a fixed version of the program.

## Files

| Path | What it is |
|---|---|
| `src/order_vulnerable.c` | Shop order program with the flaw (unsafe on purpose) |
| `src/order_fixed.c` | The same program with the flaw fixed |
| `exploit/normal-order.txt` | A normal order |
| `exploit/exploit-discount.txt` | Input that sets the discount to 100% |
| `exploit/exploit-crash.txt` | Input that crashes the program |
| `Makefile` | Builds four programs into `build/` |
| `evidence/` | Screenshots of every run, numbered 01 to 08 |

## How to run

Tested on Ubuntu (WSL 2) with `gcc` and `make`.

```bash
make
./build/order_vulnerable < exploit/exploit-discount.txt
./build/order_fixed < exploit/exploit-discount.txt
```

`make` also builds two AddressSanitizer programs (`order_vulnerable_asan` and `order_fixed_asan`). Section 5 uses them.

## 1. The program

The customer types how many basket lines they have (1 to 9). Then they type one quantity for each line. The program prints the discount and the total price.

The shop sets the discount to 0%. The customer must never change it. The order is kept in one struct:

```c
struct order {
    int quantity[9];       /* one box for each of the 9 products */
    int discount_percent;  /* set by the shop only */
};
```

## 2. The flaw

```c
for (int i = 0; i < count; i++) {
    scanf("%d", &basket.quantity[i]);   /* line 51: no check that i < 9 */
}
```

`count` comes from the user. The program never checks that it is 9 or less. C does not check array bounds, so extra values are written past the end of the array. This is an out-of-bounds write (MITRE, n.d., [CWE-787](https://cwe.mitre.org/data/definitions/787.html)).

## 3. Where the data sits in memory

An `int` takes 4 bytes. `gdb` shows the offset (the distance in bytes from the start of the struct) of each field.

```bash
gdb -batch -ex 'ptype /o struct order' build/order_vulnerable
```

Evidence: `evidence/04-memory-layout.png`.

| Field | Offset | Size |
|---|---|---|
| `quantity[0]` to `quantity[8]` | 0 to 35 | 36 bytes |
| `discount_percent` | 36 | 4 bytes |

The array has 9 boxes, numbered 0 to 8. Box number 9 is outside the array. Its address is 9 × 4 = byte 36. That is the address of `discount_percent`. So the tenth value written lands in the discount.

## 4. The exploit

Input file `exploit/exploit-discount.txt`:

```
10
1 1 1 1 1 1 1 1 1 100
```

- `10` is the count. The loop reads 10 values.
- The nine `1`s fill the nine real boxes. The loop always starts at box 0.
- The tenth value, `100`, is written into `discount_percent`.

| Input | Result | Evidence |
|---|---|---|
| `normal-order.txt` (3 lines: `1 2 1`) | Discount 0%, Total GBP 9.89 | `01` |
| `exploit-discount.txt` | Discount 100%, Total GBP 0.00. No crash | `02` |
| `exploit-crash.txt` (40 values of `7`) | Discount 7%, Total GBP 207.14, then `stack smashing detected`, exit code 134 | `03` |

One of each of the nine products costs GBP 31.82. The exploit makes it free, and the program shows no error.

The 40-line input writes far past the struct. It changes the stack canary (a guard value on the stack). When `main` ends, the C library sees the change and stops the program.

## 5. What the tools showed

The AddressSanitizer programs run the same way, for example `./build/order_vulnerable_asan < exploit/exploit-crash.txt`.

| Input | Stack canary | AddressSanitizer | Evidence |
|---|---|---|---|
| `exploit-discount.txt` | Did not stop the program | No report, exit code 0 | `02`, `05` |
| `exploit-crash.txt` | Stopped the program, exit code 134 | `stack-buffer-overflow`, exit code 1 | `03`, `06`, `07` |

- AddressSanitizer checks the edges of whole variables. Byte 36 is still inside `basket` (40 bytes), so it saw nothing wrong.
- On the crash input, UBSan reported `index 10 out of bounds`. It did not report index 9, because C allows a pointer to one place past the end of an array.

The lesson: these tools find crashes. They can miss a small overflow that changes data inside a struct. Checks in the code are still needed.

## 6. The fix

`src/order_fixed.c` keeps the same input and output. It checks every value from the user before it uses it.

| # | Secure coding practice | What it blocks |
|---|---|---|
| 1 | Check `count` is 1 to 9 before the loop | The exploit and the crash |
| 2 | Take the limit from the real array size (`sizeof`) | A wrong limit if the array changes later |
| 3 | A second limit inside the loop (defence in depth) | A write past the end if check 1 is removed |
| 4 | Check the return value of `scanf` | Letters or missing input leaving values unset |
| 5 | Check each quantity is 0 to 99 | Negative or huge quantities |
| 6 | Check the discount is 0 to 50 before billing | A wrong price if memory was changed |
| 7 | Fail securely: print an error and exit with code 1 | An order made after bad input |
| 8 | Build with `-Wall -Wextra -Werror -D_FORTIFY_SOURCE=2 -fstack-protector-strong` | Some unsafe code at build time and some attacks at run time |

Result (`evidence/08-fixed-program.png`): the normal order gives GBP 9.89 with exit code 0. Both exploit inputs are refused with exit code 1. The program prints this error:

```text
Error: the number of lines must be a whole number from 1 to 9
```

## 7. Limits

- The program shows one flaw type: a buffer overflow on a stack array.
- The crash output depends on the compiler and its flags. It can differ on another machine.
- It was tested only on Ubuntu with GCC.

## Sources

- MITRE. (n.d.). *CWE-787: Out-of-bounds write*. https://cwe.mitre.org/data/definitions/787.html
