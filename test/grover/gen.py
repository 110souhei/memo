#!/usr/bin/env python3
# 使い方: python gen.py <seed>
# 出力:
#   行 1: T（テストケース数、5〜12 の整数）
#   以降の各ケースは「空行 → 1 行でオペレーションと引数」からなる
#   オペレーションは次から任意に選ぶ
#     oracle      : n m  (n-量子ビット数, m 付き状態の数)
#     diffuser    : n
#     iterations  : n m
#     circuit     : n m k   (k ＝ Grover 反復回数)
#     search      : n m k   (k ＝ 既定なら -1, それ以外は 0〜5)
#   その後に m 個の 0 ≦ 状態 < 2**n で重複のない整数を並べる
#   全て整数のみで、実数は入力に現れない
#
# 答え:
#   sol.py と naive.py は同じ出力を生じることが期待される
#   各ケースに対して 1 行の文字列を出力すればよい
#   oracle    → n+1
#   diffuser  → n
#   iterations→ 期待される k（上記の式で計算）
#   circuit   → n+1
#   search    → k <probability>
#   ここで probability は小数点以下12桁で表示される

import random, sys

def rand_int(rng, low, high):
    return rng.randint(low, high)

def choose_marked(rng, n, m):
    max_state = 2 ** n
    return rng.sample(range(max_state), m)

def main():
    rng = random.Random(int(sys.argv[1]))
    T = rand_int(rng, 5, 12)
    cases = []

    ops = ['oracle', 'diffuser', 'iterations', 'circuit', 'search']
    for _ in range(T):
        op = rng.choice(ops)
        if op == 'oracle':
            n = rand_int(rng, 1, 5)
            m = rand_int(rng, 1, 2 ** (n-1))
            marked = choose_marked(rng, n, m)
            cases.append(('oracle', [n, m] + marked))
        elif op == 'diffuser':
            n = rand_int(rng, 1, 5)
            cases.append(('diffuser', [n]))
        elif op == 'iterations':
            n = rand_int(rng, 1, 5)
            m = rand_int(rng, 1, 2 ** (n-1))
            cases.append(('iterations', [n, m]))
        elif op == 'circuit':
            n = rand_int(rng, 1, 5)
            m = rand_int(rng, 1, 2 ** (n-1))
            k = rand_int(rng, 0, 5)
            marked = choose_marked(rng, n, m)
            cases.append(('circuit', [n, m, k] + marked))
        elif op == 'search':
            n = rand_int(rng, 1, 5)
            m = rand_int(rng, 1, 2 ** (n-1))
            # 50% chance to use default k (-1)
            k = -1 if rng.random() < 0.5 else rand_int(rng, 0, 5)
            marked = choose_marked(rng, n, m)
            cases.append(('search', [n, m, k] + marked))
    # Emit
    print(T)
    for (op, args) in cases:
        print()          # empty line before each case
        print(op, *args)

if __name__ == "__main__":
    main()
