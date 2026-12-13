# 使い方: python gen.py <seed>
# 出力:
#  - 第1行: T (5〜12) テストケース数
#  - 以降各ケース:
#    空行
#    1行目: t (整数 1〜6)          # counting qubits
#    2行目: φ0 (実数 0〜1)           # phase of first eigenvalue
#    3行目: φ1 (実数 0〜1)           # phase of second eigenvalue
#    4行目: θ (実数 -π〜π)           # rotation angle of V
# 答え: sol.py と naive.py がそれぞれ出力すること
#     2^t 行の確率配列 (小数点以下9桁)、その後予測位相 (小数点以下9桁)

import sys
import random
import math

rng = random.Random(int(sys.argv[1]))

# Number of test cases, between 5 and 12 inclusive
T = rng.randint(5, 12)
print(T)

for _ in range(T):
    # Empty line before each case
    print()
    # Counting qubits
    t = rng.randint(1, 6)
    # φ0: either a multiple of 1/2^t or a random value in [0, 1)
    if rng.random() < 0.5:
        k = rng.randint(0, (1 << t) - 1)
        phi0 = k / (1 << t)
    else:
        phi0 = rng.random()
    # φ1: random in [0, 1)
    phi1 = rng.random()
    # θ: either a special angle or a random value in [-π, π]
    if rng.random() < 0.3:
        angle = rng.choice([-math.pi, -math.pi / 2, 0.0, math.pi / 2, math.pi])
    else:
        angle = rng.uniform(-math.pi, math.pi)

    # Output the test case
    print(t)
    print(f'{phi0:.12g}')
    print(f'{phi1:.12g}')
    print(f'{angle:.12g}')
