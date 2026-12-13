# 使い方: python gen.py <seed>
# 出力:
#   1 行目: テストケース数 T
#   以降、各ケースは次の形式で与えられる
#     空行
#     行1: opid (0: teleport_circuit, 1: teleport)
#     opid ＝ 1 のとき
#       行2: α_re  α_im  β_re  β_im   (実数, 12 桁の小数点)
#
#   すべての数値は 12 桁の小数点で出力する.
#
# 答え:
#   すべての opid＝1 のケースについて、 4 行の出力を行う:
#     行1: ρ00_re  ρ00_im  ρ01_re  ρ01_im
#     行2: ρ10_re  ρ10_im  ρ11_re  ρ11_im
#     行3: prob00  prob01  prob10  prob11   (4 確率)
#     行4: fidelity
#   全ての数値は 9 桁の小数点で出力する.
#   opid＝0 のケースについては何も出力しない (空行は除く).
#
# 例:
#   入力
#     2
#
#     1
#     1.000000000000 0.000000000000 0.000000000000 0.000000000000
#     0
#
#   出力 (opid＝1 のケース)
#     1.000000000 0.000000000 0.000000000 0.000000000
#     0.000000000 0.000000000 0.000000000 0.000000000
#     0.250000000 0.250000000 0.250000000 0.250000000
#     1.000000000

import sys
import random
import math

def main() -> None:
    rng = random.Random(int(sys.argv[1]))

    tests = []

    # opid 0: teleport_circuit
    tests.append((0, None))

    def add_state(alpha_re, alpha_im, beta_re, beta_im):
        tests.append((1, (complex(alpha_re, alpha_im), complex(beta_re, beta_im))))

    # |0>
    add_state(1.0, 0.0, 0.0, 0.0)

    # |1>
    add_state(0.0, 0.0, 1.0, 0.0)

    # |+>
    a = 1.0 / math.sqrt(2)
    add_state(a, 0.0, a, 0.0)

    # |i>
    b = 1.0 / math.sqrt(2)
    add_state(0.0, 0.0, 0.0, b)

    # two random states
    for _ in range(2):
        while True:
            ar = rng.uniform(-1, 1)
            ai = rng.uniform(-1, 1)
            br = rng.uniform(-1, 1)
            bi = rng.uniform(-1, 1)
            if ar * ar + ai * ai + br * br + bi * bi > 1e-6:
                break
        add_state(ar, ai, br, bi)

    # another teleport_circuit
    tests.append((0, None))

    # output
    print(len(tests))
    for op, data in tests:
        print()
        print(op)
        if op == 1:
            alpha, beta = data
            print(f'{alpha.real:.12f} {alpha.imag:.12f} {beta.real:.12f} {beta.imag:.12f}')

if __name__ == "__main__":
    main()
