# 使い方: python gen.py <seed>
# 出力: 整数 T
# そのあと各テストケースは空行で区切られ、以下のトークン列で構成される
#   m                             (1 ≤ m ≤ 3)
#   2^m 個の複素振幅 ψ            (各振幅は実部, 虚部 の順に 2^m × 2 個の数値)
#   2^m 個の複素振幅 φ            (同上)
# すべての実数は 12 有効桁で出力する。
# 例: m=2, ψ=[1,0,0,0], φ=[0.5,0,0,0.5] は
#   2   1.0 0.0   0.0 0.0   0.0 0.0   0.0 0.0   0.5 0.0   0.0 0.0   0.5 0.0   0.0 0.0
# 答え: sol.py と naive.py は各ケースで
#   p0   2p0-1
# を 9 桁小数で各行に出力する（空白区切り）。

import random
import sys
import math
import numpy as np

rng = random.Random(int(sys.argv[1]))

def random_state(m):
    N = 1 << m
    while True:
        v = np.array([complex(rng.uniform(-1,1), rng.uniform(-1,1)) for _ in range(N)])
        norm = np.linalg.norm(v)
        if norm > 0:
            return v / norm

# ----- Special cases -----
cases = []

# 1. m=1, |0> vs |0>
cases.append((1, np.array([1+0j, 0+0j]), np.array([1+0j, 0+0j])))
# 2. m=1, |0> vs |1>
cases.append((1, np.array([1+0j, 0+0j]), np.array([0+0j, 1+0j])))
# 3. m=2, uniform vs uniform
psi_uniform = np.full(4, 0.5+0j)
cases.append((2, psi_uniform, psi_uniform))
# 4. m=2, uniform vs |00>
cases.append((2, psi_uniform, np.array([1+0j, 0+0j, 0+0j, 0+0j])))
# 5. m=3, random psi vs same psi
psi5 = random_state(3)
cases.append((3, psi5, psi5))
# 6. m=3, random psi vs phase‑shifted psi
theta = rng.uniform(0, 2*math.pi)
phi6 = psi5 * complex(math.cos(theta), math.sin(theta))
cases.append((3, psi5, phi6))

# ----- Random cases to reach T -----
T = rng.randint(5, 12)
while len(cases) < T:
    m = rng.randint(1, 3)
    psi = random_state(m)
    phi = random_state(m)
    cases.append((m, psi, phi))

print(T)
i = 0
for m, psi, phi in cases:
    # Empty line before each case (also before the first)
    print()
    print(m)
    # psi amplitudes
    for amp in psi:
        print(f'{amp.real:.12g} {amp.imag:.12g}')
    # phi amplitudes
    for amp in phi:
        print(f'{amp.real:.12g} {amp.imag:.12g}')
