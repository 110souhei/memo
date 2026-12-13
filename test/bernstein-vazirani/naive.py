# すべての入力について、ベルンシュタイン＝ヴァシェリーニアルゴリズムを完全に古典的にシミュレートし
# 最高確率のビット列（＝秘密文字列 s）とその確率を計算する

import sys
import math

def popcnt(x: int) -> int:
    return x.bit_count()

def main() -> None:
    data = sys.stdin.read().split()
    T = int(data[0])
    idx = 1
    out_lines = []

    for _ in range(T):
        # gen.py が「0 n s b」と出力するので最初の 0 を無視
        n = int(data[idx + 1])
        s = int(data[idx + 2])
        b = int(data[idx + 3])
        idx += 4

        total = 1 << n
        best_y = 0
        best_prob = -1.0

        for y in range(total):
            sum_phase = 0
            for x in range(total):
                f = popcnt(s & x) + b
                phase = -1 if (f + popcnt(x & y)) & 1 else 1
                sum_phase += phase
            amp = sum_phase / total
            prob = amp * amp  # amplitudeは実数なので確率は amp^2
            if prob > best_prob:
                best_prob = prob
                best_y = y

        out_lines.append(f"{best_y} {best_prob:.9f}")

    print("\n".join(out_lines))

if __name__ == "__main__":
    main()
