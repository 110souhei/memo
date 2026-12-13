# 使い方: python gen.py <seed>
# 出力: 第1行にテストケース数 T を出力し、以降に各テストケースを表す行を
#      改行1行から始めて「0 n s b」の4つの整数をスペース区切りで出力
# 答え: それぞれのケースに対して sol.py と naive.py は「s 1.000000000」を出力する
#      （s はそのケースで与えられた秘密文字列、確率は 9 桁小数点表記）

import sys, random

rng = random.Random(int(sys.argv[1]))

def popcnt(x: int) -> int:
    return bin(x).count("1")

# 固定のエッジケース
cases = [
    (1, 0, 0),   # n=1, s=0, b=0
    (1, 0, 1),   # n=1, s=0, b=1
    (1, 1, 0),   # n=1, s=1, b=0
    (1, 1, 1),   # n=1, s=1, b=1
    (8, (1 << 8) - 1, 0),  # n=8, s=255, b=0
    (8, (1 << 8) - 1, 1),  # n=8, s=255, b=1
]

# ランダムなテストケースを追加して合計10個にする
while len(cases) < 10:
    n = rng.randint(1, 8)
    s = rng.randint(0, (1 << n) - 1)
    b = rng.randint(0, 1)
    cases.append((n, s, b))

T = len(cases)

print(T)
for n, s, b in cases:
    print()
    print(f"0 {n} {s} {b}")
