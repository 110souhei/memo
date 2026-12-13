#!/usr/bin/env python3
# 使い方: python gen.py <seed>
# 出力: <the input this program prints, line by line, with the meaning of every value>
# 答え: <exactly what sol.py and naive.py must print for each case, line by line, with the number format (e.g. 9 decimals)>

import sys, random

rng = random.Random(int(sys.argv[1]))

# Number of test cases
T = 8
print(T)

cases = []

# Edge case: t=1, phi=0
cases.append(('ipe', 1, 0.0))
# Edge case: t=1, phi=0.5 -> phi=k/2^t deterministic
cases.append(('ipe', 1, 0.5))
# Small t=3, exact phi
k = rng.randint(0, (1 << 3) - 1)
cases.append(('ipe', 3, k / 8))
# Small t=4, random phi
cases.append(('ipe', 4, rng.random()))
# t=5, exact phi for k
k = rng.randint(0, (1 << 5) - 1)
cases.append(('ipe', 5, k / 32))
# t=6, random phi
cases.append(('ipe', 6, rng.random()))
# t=7, exact phi
k = rng.randint(0, (1 << 7) - 1)
cases.append(('ipe', 7, k / 128))
# t=8, random phi
cases.append(('ipe', 8, rng.random()))

for op, t, phi in cases:
    # empty line before each case
    print()
    # operation identifier
    print(op)
    print(t)
    print(f'{phi:.12g}')
