# 使い方: python gen.py <seed>
# 出力:
#   行 1: T (テストケース数, 5〜12)
#   それぞれのケースの前に 1 行空行
#   その後 1 行に n と f[0] … f[2^n-1] を空白区切りで出力
# 答え: sol.py と naive.py はそれぞれ 1 行に
#   <結果ラベル> <p0> （p0 は 9 桁小数で出力）

import random, sys

rng = random.Random(int(sys.argv[1]))

# 予め決めた境界ケース（すべて固定またはバランス）
cases = [
    (1, [0, 0]),                      # constant 0
    (1, [1, 1]),                      # constant 1
    (1, [0, 1]),                      # balanced (n=1)
    (2, [0, 0, 0, 0]),                # constant 0 (n=2)
    (2, [1, 1, 1, 1]),                # constant 1 (n=2)
    (2, [0, 1, 0, 1]),                # balanced (n=2)
    (3, [0, 0, 0, 0, 1, 1, 1, 1]),    # balanced (n=3, 4 ones)
    (5, [0] * 32),                    # constant 0 (n=5)
    (5, [1] * 32),                    # constant 1 (n=5)
    (5, [0] * 16 + [1] * 16),         # balanced (n=5, 16 ones)
]

# ランダムに並べ替えても構わない
rng.shuffle(cases)

T = len(cases)
print(T)
for n, f in cases:
    print()  # 空行
    # 出力形式: n f[0] f[1] ... f[2^n-1]
    tokens = [str(n)] + [str(x) for x in f]
    print(' '.join(tokens))
