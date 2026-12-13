#!/usr/bin/env python3
# ブラートフォースで反復 位相推定を実行する

import sys, math, numpy as np

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    outputs = []
    for _ in range(T):
        op = next(it)        # 'ipe'
        t = int(next(it))
        phi = float(next(it))
        y = 0
        probs = []
        for r in range(t):
            # これまでに決定されたビットから omega を計算
            mod_val = y % (1 << r) if r > 0 else 0
            omega = mod_val / (1 << (r + 1))
            # 真ん中の角度
            theta = math.pi * ( (1 << (t - 1 - r)) * phi - omega )
            # ancilla が 0 になる確率
            P0 = math.cos(theta)**2
            P1 = 1.0 - P0
            # 1 を選ぶかどうか
            if P1 > P0 + 1e-12:
                bit = 1
                prob = P1
            else:
                bit = 0
                prob = P0
            y |= (bit << r)
            probs.append(prob)
        outputs.append(str(y))
        outputs.extend(f'{p:.9f}' for p in probs)
    sys.stdout.write("\n".join(outputs))

if __name__ == "__main__":
    main()
