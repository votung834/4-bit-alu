# 4-bit Arithmetic Logic Unit

**V0.1 · 4-bit adder in Tinkercad (simulated)**
74HC283 · DIP switches · LEDs

This project will build a simulated 4-bit ALU in stages. The first stage is a 4-bit adder built around one 74HC283. It gave the expected result in all five manual test cases. The other 251 input combinations have not been checked.

![4-bit adder in Tinkercad](results/v0.1/adder-circuit.jpg)

[Wiring](docs/v0.1-wiring.md) · [Test cases](data/v0.1-test-cases.csv) · [Screenshots](results/v0.1)

## V0.1 results

| A | B | Carry | Sum | Decimal |
|---|---|---:|---:|---|
| 0000 | 0000 | 0 | 0000 | 0 + 0 = 0 |
| 0011 | 0010 | 0 | 0101 | 3 + 2 = 5 |
| 0111 | 0001 | 0 | 1000 | 7 + 1 = 8 |
| 1111 | 0001 | 1 | 0000 | 15 + 1 = 16 |
| 1111 | 1111 | 1 | 1110 | 15 + 15 = 30 |

## Planned operations

| S1 S0 | Operation |
|---|---|
| 00 | A + B |
| 01 | A − B |
| 10 | A AND B |
| 11 | A OR B |

## Stages

1. V0.1: 4-bit adder (done)
2. V0.2: subtraction
3. V0.3: AND, OR, result selection and overflow flag
4. V0.4: automated test of all 1,024 input combinations with an Arduino

All work is simulation only. No physical circuit has been built.
