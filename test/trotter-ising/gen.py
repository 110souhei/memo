#!/usr/bin/env python3
# 使い方: python gen.py <seed>
# 出力: T（テストケース数）\n
#      以降、1 行空白\n
#      op n J h t steps
#      ここで op: 0 で状態ベクトルを要求、1 で磁化を要求
#      J, h は [-1,1] の範囲を持つ実数、t は [0,2]、steps は 1〜5 の整数
# 答え: sol.py と naive.py はそれぞれの op に応じて
#       0 の場合は各振幅を「real imag」形式で 9 桁小数点で 1 行ずつ出力
#       1 の場合は磁化を 1 行に 9 桁小数点で出力
#       すべての出力は決定的であり、入力に対して唯一になる

import sys
import random

def main() -> None:
    seed = int(sys.argv[1])
    rng = random.Random(seed)

    cases = []

    # Edge case 1: trivial |0> with zero Hamiltonian and time
    cases.append((0, 1, 0.0, 0.0, 0.0, 1))

    # Edge case 2: single qubit with field
    cases.append((0, 1, 0.5, 0.0, 1.5, 1))

    # Edge case 3: two qubits, no coupling
    cases.append((0, 2, 0.0, 0.0, 1.0, 1))

    # Edge case 4: symmetric case (expect equal |01> and |10> amplitudes)
    cases.append((0, 2, 1.0, 1.0, 1.0, 5))

    # Edge case 5: magnetization for n=3
    cases.append((1, 3, -1.0, 0.5, 2.0, 3))

    # Random cases
    for _ in range(3):
        op = rng.choice([0, 1])
        n = rng.randint(1, 4)
        J = rng.uniform(-1.0, 1.0)
        h = rng.uniform(-1.0, 1.0)
        t = rng.uniform(0.0, 2.0)
        steps = rng.randint(1, 5)
        cases.append((op, n, J, h, t, steps))

    # Prepare output
    out_lines = [str(len(cases))]
    for op, n, J, h, t, steps in cases:
        out_lines.append('')
        out_lines.append(f'{op} {n} {J:.12g} {h:.12g} {t:.12g} {steps}')

    sys.stdout.write('\n'.join(out_lines))

if __name__ == "__main__":
    main()
