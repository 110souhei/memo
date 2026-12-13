# 使い方: python gen.py <seed>
# 出力: 1 行目にテストケース数 T を出力し、続く T 枚のケースの前には必ず空行を入れる。
# 各ケースは 1 行で次の項目から構成される（スペース区切り）：
#   operation_id (ここでは bitflip を呼び出す 1 が固定)
#   alpha_real alpha_imag   -- 初期状態 |ψ> = α|0> + β|1> の α の実部・虚部
#   beta_real  beta_imag    -- 同上 β の実部・虚部
#   error_qubit               -- -1 (エラーなし)、0, 1, 2 のいずれか
#   theta                    -- 0 以上 π 以下の実数
# すべての実数は 12 有効数字で出力される。
#
# 答え: 各ケースごとに 1 行、スペース区切りで次を出力し、各実数は小数点以下 9 桁で表示される：
#   fidelity  P(00)  P(01)  P(10)  P(11)

import sys
import math
import random

rng = random.Random(int(sys.argv[1]))

# Helper to format a floating point number with 12 significant digits
def f12(x):
    return f'{x:.12g}'

# Helper to format a floating point number with 9 decimal places
def f9(x):
    return f'{x:.9f}'

# Deterministic test cases
cases = []

# 1. |0> state, no error, theta = 0
cases.append((1.0,0.0, 0.0,0.0, -1, 0.0))

# 2. |1> state, no error, theta = 0
cases.append((0.0,0.0, 1.0,0.0, -1, 0.0))

# 3. |+> state (real), no error, theta = 0
s = 1.0/math.sqrt(2)
cases.append((s,0.0, s,0.0, -1, 0.0))

# 4. |+i> state, no error, theta = 0
cases.append((s,0.0, 0.0,s, -1, 0.0))

# 5. |0>, error on qubit 0, theta = π
cases.append((1.0,0.0, 0.0,0.0, 0, math.pi))

# 6. |0>, error on qubit 0, theta = π/2
cases.append((1.0,0.0, 0.0,0.0, 0, math.pi/2))

# 7. |0>, error on qubit 1, theta = π/2
cases.append((1.0,0.0, 0.0,0.0, 1, math.pi/2))

# 8. |0>, error on qubit 2, theta = π/2
cases.append((1.0,0.0, 0.0,0.0, 2, math.pi/2))

# Random test cases
for _ in range(4):
    # random complex amplitudes
    while True:
        a_r = rng.uniform(-1, 1)
        a_i = rng.uniform(-1, 1)
        b_r = rng.uniform(-1, 1)
        b_i = rng.uniform(-1, 1)
        norm = math.hypot(a_r, a_i, b_r, b_i)
        if norm > 0:
            break
    a_r /= norm
    a_i /= norm
    b_r /= norm
    b_i /= norm
    error_qubit = rng.choice([-1, 0, 1, 2])
    theta = rng.uniform(0, math.pi)
    cases.append((a_r, a_i, b_r, b_i, error_qubit, theta))

T = len(cases)
print(T)
for case in cases:
    print()
    # operation_id = 1
    line = ['1']
    line += [f12(v) for v in case]
    print(' '.join(line))
