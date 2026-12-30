# Technical report: 4-bit Arithmetic Logic Unit

Simulation only, built in Tinkercad Circuits from 74HC logic ICs. No physical circuit has been built.

## Summary

The ALU takes two 4-bit numbers, A and B, and computes A + B, A − B, A AND B or A OR B. Two select lines, S1 and S0, choose the operation. Addition and subtraction share one 74HC283 adder. In the final test an Arduino Uno applied all 1,024 input combinations to the simulated circuit, and every result, carry and overflow output matched a separate Python model.

## 1. Design question

Do addition and subtraction need separate circuits?

In 4-bit two's complement, −B = (NOT B) + 1, so A − B = A + (NOT B) + 1. An adder can therefore subtract if B is inverted and the carry-in is set to 1. An XOR gate does the inversion on demand: B XOR 0 = B, and B XOR 1 = NOT B. One control line, S0, drives four XOR gates and the carry-in together.

Example, 5 − 3: 0101 + 1100 + 1 = 1 0010. The 4-bit result is 0010 = 2, and Carry = 1 means no borrow.

| | Separate adder and subtractor | Shared adder (used here) |
|---|---|---|
| Adders | 2 × 74HC283 | 1 × 74HC283 |
| Inverting B | 1 × 74HC04 | 1 × 74HC86 |
| Choosing the result | 1 × 74HC157 | not needed |
| Total ICs | 4 | 2 |

The separate version was only estimated on paper. It was not built.

## 2. Circuit

| S1 S0 | Result Y |
|---|---|
| 00 | A + B |
| 01 | A − B |
| 10 | A AND B |
| 11 | A OR B |

**Selecting the result.** The Tinkercad component list has no multiplexer, so each output bit uses AND and OR gates:

Y = (Sum · NOT S1) + (A · B · S1) + ((A + B) · S1 · S0)

Here · is AND and + is OR. The middle term is also active for A OR B. That is harmless, because A AND B is always contained in A OR B, and it saves one gate input per bit.

**Overflow.** Overflow = (A3 XOR Sum3) · (B3' XOR Sum3) · NOT S1, where B3' is B3 after the XOR stage. It is 1 when both numbers entering the adder have the same sign and the sum has the other sign. The same expression covers addition and subtraction.

**Removing an IC.** The first V0.3 layout used 11 ICs on three breadboards, with a 74HC04 only to produce NOT S1. The second 74HC86 had unused gates, and S1 XOR 1 = NOT S1, so one of them replaced the 74HC04. The final layout has 10 ICs on two breadboards: one 74HC283, two 74HC86, two 74HC11, two 74HC08 and three 74HC32.

## 3. Testing

| Version | What was tested | Cases in Tinkercad | Correct |
|---|---|---:|---:|
| V0.1 | Adder | 5 | 5 |
| V0.2 | Add and subtract | 11 | 11 |
| V0.3 | All four operations, overflow | 32 | 32 |
| V0.4 | Every input combination | 1,024 | 1,024 |

For V0.4 the switches were replaced by an Arduino Uno. It sets A, B, S1 and S0, waits 5 ms, reads Y, Carry and Overflow, and prints one line per case. It does not know the correct answers. [check_results.py](../test/check_results.py) works them out with integer arithmetic instead of gate equations and compares them with the [log](../data/v0.4-exhaustive-test.csv).

| Operation | Correct | Overflow = 1 |
|---|---:|---:|
| A + B | 256 / 256 | 64 |
| A − B | 256 / 256 | 64 |
| A AND B | 256 / 256 | 0 |
| A OR B | 256 / 256 | 0 |

![Finished test in Tinkercad](../results/v0.4/exhaustive-test-finished.jpg)

A quarter of all additions and subtractions overflow the signed range −8 to 7. In those cases Y alone gives the wrong signed answer, for example 5 + 3 = 1000, which reads as −8. This is why the overflow output is needed.

## 4. Limits

- Tinkercad checks logic. The test does not show propagation delay, noise, loading or wiring faults in real hardware.
- Each case was read once the outputs had settled. Short glitches while inputs change were not examined.
- Carry has no meaning for AND and OR. It still follows the adder and should be ignored.
- The ALU has no registers or clock, so it cannot store a result.

## 5. Conclusion

One adder is enough for both operations. The cost is four XOR gates and one control line, instead of a second adder and a selector. The exhaustive test found no error in the simulated circuit.

Possible next steps are a Zero flag, a register to hold the result, and measuring the delay on real parts.

## Files

- Wiring: [V0.1](v0.1-wiring.md), [V0.2](v0.2-wiring.md), [V0.3](v0.3-wiring.md), [V0.4](v0.4-wiring.md)
- [Connection lists](../circuits), [test data](../data), [test code](../test), [screenshots](../results)
