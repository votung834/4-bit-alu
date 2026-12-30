"""Compare the V0.4 Arduino log with an independent model of the ALU.

Usage: python3 check_results.py [path/to/v0.4-exhaustive-test.csv]
"""
import csv
import sys
from pathlib import Path

DEFAULT = Path(__file__).resolve().parent.parent / "data" / "v0.4-exhaustive-test.csv"
NAMES = {(0, 0): "A + B", (0, 1): "A - B", (1, 0): "A AND B", (1, 1): "A OR B"}


def signed(value):
    """Read a 4-bit pattern as a two's complement number (-8 to 7)."""
    return value - 16 if value >= 8 else value


def expected(s1, s0, a, b):
    """Return (y, carry, overflow) using integer arithmetic, not gates."""
    # The adder is not switched off for AND and OR, so Carry follows S0 only:
    # carry out of a + b when S0 = 0, "no borrow" for a - b when S0 = 1.
    carry = int(a >= b) if s0 else int(a + b > 15)
    if s1:
        return (a | b if s0 else a & b), carry, 0
    true_result = signed(a) - signed(b) if s0 else signed(a) + signed(b)
    y = (a - b if s0 else a + b) % 16
    return y, carry, int(not -8 <= true_result <= 7)


def main():
    path = Path(sys.argv[1]) if len(sys.argv) > 1 else DEFAULT
    with open(path, newline="") as f:
        rows = [tuple(int(v) for v in row.values()) for row in csv.DictReader(f)]

    inputs = {r[:4] for r in rows}
    wanted = {(s1, s0, a, b) for s1 in (0, 1) for s0 in (0, 1)
              for a in range(16) for b in range(16)}
    if len(rows) != 1024 or inputs != wanted:
        sys.exit(f"Incomplete log: {len(rows)} rows, {len(inputs & wanted)} of 1024 inputs")

    wrong = [r for r in rows if r[4:] != expected(*r[:4])]
    for (s1, s0), name in NAMES.items():
        group = [r for r in rows if r[:2] == (s1, s0)]
        bad = sum(r[:2] == (s1, s0) for r in wrong)
        flagged = sum(r[6] for r in group)
        print(f"{name:8} {len(group) - bad}/{len(group)} correct, overflow flagged {flagged} times")
    for r in wrong[:20]:
        print("MISMATCH", r, "expected", expected(*r[:4]))
    print(f"Total    {len(rows) - len(wrong)}/{len(rows)} correct")
    sys.exit(1 if wrong else 0)


if __name__ == "__main__":
    main()
