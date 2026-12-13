#!/usr/bin/env python3
# -*- coding: utf-8 -*-

# 直接的な DFT による QFT を実装するブラインドフォース

import sys, math

def dft_qft(amps, inverse):
    """計算量は小さい (n <= 5) ので直接 DFT で求める。"""
    n = int(math.log2(len(amps)))
    N = len(amps)
    factor = 1.0 / math.sqrt(N)
    out = [0+0j] * N
    sign = -1.0 if inverse else 1.0
    for y in range(N):
        s = 0+0j
        for x in range(N):
            theta = sign * 2 * math.pi * x * y / N
            s += amps[x] * complex(math.cos(theta), math.sin(theta))
        out[y] = factor * s
    return out

def main():
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    for _ in range(T):
        op = int(data[idx]); idx += 1
        n = int(data[idx]); idx += 1
        N = 2 ** n
        amps = []
        for _ in range(N):
            re = float(data[idx]); im = float(data[idx+1]); idx += 2
            amps.append(complex(re, im))
        result = dft_qft(amps, inverse=bool(op))
        line = " ".join(f"{c.real:.9f} {c.imag:.9f}" for c in result)
        print(line)

if __name__ == "__main__":
    main()
