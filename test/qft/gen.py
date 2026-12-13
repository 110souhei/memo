#!/usr/bin/env python3
# -*- coding: utf-8 -*-

# 使い方: python gen.py <seed>
# 出力:
#   1 行目にテストケース数 T (5 〜 12) を出力します。
#   各ケースは空行で始まり、次に操作 ID (0 = 正向け QFT, 1 = 逆向け QFT)
#   その次にクォビット数 n (1〜5) を出力します。
#   続く 2^n 行に振幅の実部と虚部 (空白区切り) を 12 桁有効数字で出力します。
#   例:
#       0           ← 操作 ID
#       2           ← n
#       0.7071 0     ← インデックス 0
#       0 0.7071     ← インデックス 1
#
# 答え:
#   sol.py と naive.py は同じ入力を読み取り、各ケースについて
#   qft_circuit(n, inverse).evolve(Statevector) を適用した結果の振幅
#   (実部・虚部) を 9 桁小数で出力します。
#   出力は 1 行で空白区切りにして 2^n 個の 2 つの数 (実部, 虚部)
#   を順番に並べます。 例:
#       0.707107000 0.000000000 0.000000000 0.707107000

import random, math
import sys

rng = random.Random(int(sys.argv[1]))

T = 9
print(T)

def rand_norm(n):
    """ランダムな正規化済み振幅を生成"""
    vec = []
    for _ in range(2**n):
        re = rng.normalvariate(0, 1)
        im = rng.normalvariate(0, 1)
        vec.append(complex(re, im))
    mag = math.sqrt(sum(abs(c)**2 for c in vec))
    return [c / mag for c in vec]

def basis(n, idx):
    """インデックス idx で 1、その他は 0 の振幅"""
    vec = []
    for i in range(2**n):
        if i == idx:
            vec.append(1+0j)
        else:
            vec.append(0+0j)
    return vec

def equal(n):
    """全て等しい振幅 (1/√N)"""
    val = 1 / math.sqrt(2**n)
    return [complex(val, 0) for _ in range(2**n)]

cases = [
    (0, 1, rand_norm),          # 正向け QFT, n=1, ランダム
    (0, 1, lambda n: basis(n, 0)), # 正向け QFT, n=1, 基底 0
    (0, 1, lambda n: basis(n, 1)), # 正向け QFT, n=1, 基底 1
    (0, 2, rand_norm),          # 正向け QFT, n=2, ランダム
    (0, 2, lambda n: equal(n)), # 正向け QFT, n=2, 等しい振幅
    (0, 3, rand_norm),          # 正向け QFT, n=3, ランダム
    (1, 1, rand_norm),          # 逆向け QFT, n=1, ランダム
    (1, 2, lambda n: basis(n, 0)), # 逆向け QFT, n=2, 基底 0
    (1, 2, lambda n: basis(n, 1)), # 逆向け QFT, n=2, 基底 1
]

for op, n, gen in cases:
    print()                 # 空行でケースを区切る
    print(op)
    print(n)
    vec = gen(n)
    for c in vec:
        re, im = c.real, c.imag
        print(f'{re:.12g} {im:.12g}')
