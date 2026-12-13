# 使い方: python gen.py <seed>
# 出力: まず最初に <T> を出力し、各テストケースは空行で区切られます。
#   - 各ケースは「操作 ID と必要な引数」を空白区切りで1行に記述します。
#   - 操作 ID 1 は find_order(a, N) を検証。引数は N a 。
#   - 操作 ID 2 は shor_factor(N) を検証。引数は N 。
# 答え: sol.py と naive.py はそれぞれ同じ出力を生成します。
#   - 操作 1 の答えは見つけた階乗 r を整数で出力します。
#   - 操作 2 の答えは N の 2 つの素因数を昇順で空白区切りで出力します。
# 数値は整数で十分です。実数は使用しません。

import random, sys, math

rng = random.Random(int(sys.argv[1]))

def pick_op2(existing, rng):
    choices = [15, 21, 33, 35]
    for n in choices:
        if n not in existing:
            return n
    return None

def main():
    T = rng.randint(5, 12)
    cases = []
    op2_done = set()
    for _ in range(T):
        # 30% chance to try an operation‑2 case, but only two at most
        if len(op2_done) < 2 and rng.random() < 0.3:
            N = pick_op2(op2_done, rng)
            if N is None:
                # fallback to op1
                op = 1
                N = rng.randint(3, 31)
                a = rng.choice([x for x in range(2, N) if math.gcd(x, N) == 1])
                cases.append((op, [N, a]))
            else:
                op = 2
                op2_done.add(N)
                cases.append((op, [N]))
        else:
            op = 1
            N = rng.randint(3, 31)
            candidates = [x for x in range(2, N) if math.gcd(x, N) == 1]
            a = rng.choice(candidates)
            cases.append((op, [N, a]))

    # Output
    print(T)
    for op, args in cases:
        print()
        line = " ".join([str(op)] + [str(a) for a in args])
        print(line)

if __name__ == "__main__":
    main()
