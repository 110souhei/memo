# FILE: gen.py
# 使い方: python gen.py <seed>
# 出力:
#   - 1 行目: テストケース数 T (5 ≦ T ≦ 12)
#   - 以降: 1 つの空行の後にテストケースを 1 行で表す
#       m0 m1 theta
#     m0, m1 は 0 か 1
#     theta は 0 ≦ theta ≤ π, 小数点以下 12 桁の有効数字で出力
#   例:
#   10
#
#   0 0 0.0
#
#   0 1 0.0
#   ...
#
# 答え:
#   sol.py と naive.py は各ケースに対して
#   4 本の確率値を 9 桁小数で 1 行ずつ出力
#   (行順: |00>, |01>, |10>, |11>)

import random, sys, math

rng = random.Random(int(sys.argv[1]))

# 生成するケース数（5〜12）
T = rng.randint(5, 12)
print(T)

for _ in range(T):
    # 空行の挿入
    print()
    m0 = rng.randint(0, 1)
    m1 = rng.randint(0, 1)
    theta = rng.random() * math.pi
    print(f"{m0} {m1} {theta:.12g}")
