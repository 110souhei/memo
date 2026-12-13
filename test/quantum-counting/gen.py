#!/usr/bin/env python3
# 使い方: python gen.py <seed>
# 出力: 
#   第1行: テストケース数 T
#   その後、各ケースの前に空行を1行
#   各ケース:
#     1行目: n t   (n: 検索に使う量子ビット, t: 計数に使うビット)
#     2行目: k     (マークされた状態の個数)
#     3行目: マークされた状態のインデックスを空白で区切ったリスト（k>0 のときのみ）
#   すべての数は整数である
# 答え:
#   各ケースについて2行で出力される
#     1行目: 2^t 個の確率値（小数9桁）を空白で区切って並べる
#     2行目: 推定したマーク項目数 M_est（小数6桁）
#   出力は入力と同じ順序で行われる

import sys, random

def main():
    seed = int(sys.argv[1])
    rng = random.Random(seed)

    # -------- predetermined edge cases ---------------------------------------
    preset = [
        (1, 2, []),                                 # empty, minimal n
        (1, 5, [0]),                                 # single marked, max t
        (1, 5, [0, 1]),                              # all marked
        (2, 2, [0, 1]),                              # all marked for n=2
        (3, 3, [2, 5, 7]),                              # few random
        (4, 5, [0]),                                 # single marked, max t
        (4, 2, [0, 1, 2, 3, 4, 5, 6, 7]),          # half marked
        (4, 3, list(range(16))),                    # all marked for n=4
    ]

    cases = []
    seen = set()
    for n, t, marks in preset:
        marks_sorted = tuple(sorted(marks))
        key = (n, t, marks_sorted)
        if key not in seen:
            seen.add(key)
            cases.append((n, t, marks_sorted))

    # -------- generate random additional cases --------------------------------
    T_min = len(cases)
    T = rng.randint(5, 12)
    if T < T_min:
        T = T_min

    while len(cases) < T:
        n = rng.randint(1, 4)
        t = rng.randint(2, 5)
        mmax = 1 << n
        k = rng.randint(0, mmax)
        marks = tuple(sorted(rng.sample(range(mmax), k)))
        key = (n, t, marks)
        if key in seen:
            continue
        seen.add(key)
        cases.append(key)

    # -------- output ---------------------------------------------------------
    print(len(cases))
    for n, t, marks in cases:
        print()                     # empty line before case
        print(f"{n} {t}")
        print(len(marks))
        if len(marks) > 0:
            print(" ".join(str(m) for m in marks))

if __name__ == "__main__":
    main()
