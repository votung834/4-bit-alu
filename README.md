# 4-bit Arithmetic Logic Unit

**V0.4 · Four operations with an overflow flag, tested on all 1,024 inputs, simulated in Tinkercad**
74HC283 · 74HC86 · 74HC08 · 74HC11 · 74HC32 · Arduino Uno

A simulated 4-bit ALU, built in stages. It adds, subtracts, and computes bitwise AND and OR. Two switches, S1 and S0, choose the operation. Addition and subtraction share a single 74HC283: S0 controls four XOR gates that invert B, and also drives the carry-in, so A − B is computed as A + (NOT B) + 1.

**[Technical report](docs/technical-report.md)**

![4-bit ALU in Tinkercad](results/v0.3/alu-circuit.jpg)

| S1 S0 | Operation |
|---|---|
| 00 | A + B |
| 01 | A − B |
| 10 | A AND B |
| 11 | A OR B |

- V0.4: [wiring](docs/v0.4-wiring.md) · [test log](data/v0.4-exhaustive-test.csv) · [test code](test) · [screenshots](results/v0.4)
- V0.3: [wiring](docs/v0.3-wiring.md) · [test cases](data/v0.3-test-cases.csv) · [screenshots](results/v0.3)
- V0.2: [wiring](docs/v0.2-wiring.md) · [test cases](data/v0.2-test-cases.csv) · [screenshots](results/v0.2)
- V0.1: [wiring](docs/v0.1-wiring.md) · [test cases](data/v0.1-test-cases.csv) · [screenshots](results/v0.1)
- [Tinkercad links and connection lists](circuits)

## Results

An Arduino Uno in the simulation applied every input combination and logged the outputs. A Python script compared the log with a separate model.

| Operation | Correct | Overflow = 1 |
|---|---:|---:|
| A + B | 256 / 256 | 64 |
| A − B | 256 / 256 | 64 |
| A AND B | 256 / 256 | 0 |
| A OR B | 256 / 256 | 0 |

Selected cases:

| Operation | Y | Carry | Overflow | Meaning |
|---|---:|---:|---:|---|
| 0011 + 0010 | 0101 | 0 | 0 | 3 + 2 = 5 |
| 0101 + 0011 | 1000 | 0 | 1 | 5 + 3 = 8, outside the signed range |
| 1111 + 0001 | 0000 | 1 | 0 | unsigned 15 + 1 = 16; signed −1 + 1 = 0 |
| 0101 − 0011 | 0010 | 1 | 0 | 5 − 3 = 2 |
| 0011 − 0101 | 1110 | 0 | 0 | 3 − 5 = −2 |
| 1000 − 0001 | 0111 | 1 | 1 | signed −8 − 1 = −9, outside the signed range |
| 1100 AND 1010 | 1000 | ignore | 0 | |
| 1100 OR 1010 | 1110 | ignore | 0 | |

In subtraction, Carry = 1 means no borrow and Carry = 0 means a borrow. Carry has no meaning for AND and OR.

## Stages

1. V0.1: 4-bit adder (done)
2. V0.2: subtraction (done)
3. V0.3: AND, OR, result selection and overflow flag (done)
4. V0.4: automated test of all 1,024 input combinations with an Arduino (done)

All work is simulation only. No physical circuit has been built.
