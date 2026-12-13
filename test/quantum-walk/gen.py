# 使い方: python gen.py <seed>
# 出力: 
#   T                                     (number of test cases)
#   For each case, preceded by a blank line:
#     op n steps                          (when op == 1, i.e. walk_circuit)
#     op n steps c0r c0i c1r c1i           (when op == 2, i.e. walk_distribution)
#   op = 1 → walk_circuit(n, steps)
#   op = 2 → walk_distribution(n, steps, coin0)
#   Real numbers in the input are printed with 12 significant digits.
#   Complex numbers are given as two real numbers (real part, imaginary part).
# 答え:
#   For op == 1: a single integer, the total number of gates in the circuit.
#   For op == 2: 2**n floating‑point probabilities, each printed with 9 decimal places and separated by a space.

import random
import sys
import math

rng = random.Random(int(sys.argv[1]))

# Number of test cases, between 5 and 12 inclusive
T = rng.randint(5, 12)
print(T)

# Predefined coin states
inv_sqrt2 = 1 / math.sqrt(2)
special_coins = [
    (complex(1, 0),   complex(0, 0)),                    # |0>
    (complex(0, 0),   complex(0, 1)),                    # |1>
    (complex(inv_sqrt2, 0), complex(0, inv_sqrt2)),     # (|0> + i|1>)/sqrt(2)
]

for _ in range(T):
    # Empty line before each case
    print()

    op = rng.choice([1, 2])  # 1: walk_circuit, 2: walk_distribution

    n = rng.randint(1, 4)    # 1 <= n <= 4
    steps = rng.randint(0, 10)  # 0 <= steps <= 10

    if op == 1:
        # walk_circuit: only n and steps
        print(f"{op} {n} {steps}")
    else:
        # walk_distribution: need coin0
        coin_idx = rng.randint(0, 3)
        if coin_idx < 3:
            c0, c1 = special_coins[coin_idx]
        else:
            # Random non‑zero complex vector
            while True:
                r0 = rng.uniform(-1, 1)
                i0 = rng.uniform(-1, 1)
                r1 = rng.uniform(-1, 1)
                i1 = rng.uniform(-1, 1)
                if r0 != 0 or i0 != 0 or r1 != 0 or i1 != 0:
                    break
            c0 = complex(r0, i0)
            c1 = complex(r1, i1)

        # Print with 12 significant digits
        print(f"{op} {n} {steps}"
              f" {c0.real:.12g} {c0.imag:.12g}"
              f" {c1.real:.12g} {c1.imag:.12g}")
