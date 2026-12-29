# 4-bit Arithmetic Logic Unit

**V0.2 · Addition and subtraction with one adder, simulated in Tinkercad**
74HC283 · 74HC86 · DIP switches · LEDs

This project will build a simulated 4-bit ALU in stages. V0.2 adds and subtracts with a single 74HC283. A SUB switch controls four XOR gates that invert B, and also drives the carry-in, so A − B is computed as A + (NOT B) + 1.

![Adder and subtractor in Tinkercad](results/v0.2/add-sub-circuit.jpg)

V0.2: [wiring](docs/v0.2-wiring.md) · [test cases](data/v0.2-test-cases.csv) · [screenshots](results/v0.2)
V0.1: [wiring](docs/v0.1-wiring.md) · [test cases](data/v0.1-test-cases.csv) · [screenshots](results/v0.1)

## V0.2 results

The circuit gave the expected output in all 11 manual test cases. V0.2 has 512 input combinations, so most remain unchecked.

| Operation | Carry | Sum | Meaning |
|---|---:|---:|---|
| 0000 + 0000 | 0 | 0000 | 0 + 0 = 0 |
| 0011 + 0010 | 0 | 0101 | 3 + 2 = 5 |
| 0111 + 0001 | 0 | 1000 | 7 + 1 = 8 |
| 1000 + 0001 | 0 | 1001 | 8 + 1 = 9 |
| 1111 + 0001 | 1 | 0000 | 15 + 1 = 16 |
| 1111 + 1111 | 1 | 1110 | 15 + 15 = 30 |
| 0101 − 0011 | 1 | 0010 | 5 − 3 = 2 |
| 0011 − 0101 | 0 | 1110 | 3 − 5 = −2 |
| 0000 − 0001 | 0 | 1111 | 0 − 1 = −1 |
| 1000 − 0001 | 1 | 0111 | 8 − 1 = 7 |
| 1111 − 1111 | 1 | 0000 | 15 − 15 = 0 |

In subtraction, Carry = 1 means no borrow and Carry = 0 means a borrow.

## Planned operations

| S1 S0 | Operation | Status |
|---|---|---|
| 00 | A + B | Working |
| 01 | A − B | Working |
| 10 | A AND B | V0.3 |
| 11 | A OR B | V0.3 |

## Stages

1. V0.1: 4-bit adder (done)
2. V0.2: subtraction (done)
3. V0.3: AND, OR, result selection and overflow flag
4. V0.4: automated test of all 1,024 input combinations with an Arduino

All work is simulation only. No physical circuit has been built.
