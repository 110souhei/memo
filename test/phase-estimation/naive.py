#!/usr/bin/env python3
# 直線的に各入力に対してフェーズ推定の確率分布と推定位相を求める
import sys
import numpy as np

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        t = int(next(it))
        phi0 = float(next(it))
        _ = next(it)  # φ1
        _ = next(it)  # θ
        N = 1 << t
        probs = []
        maxp = -1.0
        maxk = 0
        for k in range(N):
            theta = 2.0 * np.pi * (phi0 - k / N)
            j = np.arange(N, dtype=np.float64)
            val = np.exp(1j * theta * j).sum()
            amp = val / N
            p = abs(amp) ** 2
            probs.append(p)
            if p > maxp:
                maxp, maxk = p, k
        # いままで見た最大確率に1e-9以内のもののうち最小kを選ぶ
        for k, p in enumerate(probs):
            if p >= maxp - 1e-9 and k < maxk:
                maxk = k
        estimate = maxk / N
        # 出力
        out_lines.extend(f'{p:.9f}' for p in probs)
        out_lines.append(f'{estimate:.9f}')
    sys.stdout.write('\n'.join(out_lines))

if __name__ == "__main__":
    main()
