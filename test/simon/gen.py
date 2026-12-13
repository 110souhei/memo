# 使い方: python gen.py <seed>
# 出力: テストケースの数 T (1 行)
#    1 行空白
#    n f0 f1 ... f(2^n-1)   (各テストケースの入力)
# 答え: それぞれのテストケースに対する隠れ文字列 s を整数で 1 行ずつ出力
import random, sys

def main():
    seed = int(sys.argv[1])
    rng = random.Random(seed)

    # number of test cases
    T = rng.randint(5, 12)

    # For reproducibility and coverage we will create a few specific cases,
    # then fill the rest with random ones.

    cases = []

    # deterministic special cases
    # n=1, all possibilities
    cases.append((1, 0))  # s = 0 -> permutation
    cases.append((1, 1))  # s = 1
    # n=2, s=0 and a non-zero s
    cases.append((2, 0))
    cases.append((2, rng.randint(1, 3)))  # random non-zero
    # n=3, random
    cases.append((3, rng.randint(0, 7)))
    # n=4, random
    cases.append((4, rng.randint(0, 15)))

    # ensure we have at most T cases
    while len(cases) < T:
        n = rng.randint(1, 4)
        s = rng.randint(0, (1 << n) - 1)
        cases.append((n, s))

    # trim to T cases
    cases = cases[:T]

    # function to generate f given n and s
    def generate_f(n, s):
        size = 1 << n
        mapping = [-1] * size
        if s == 0:
            perm = list(range(size))
            rng.shuffle(perm)
            for i in range(size):
                mapping[i] = perm[i]
        else:
            distinct_labels = rng.sample(range(size), size // 2)
            label_index = 0
            seen = set()
            for x in range(size):
                if x in seen:
                    continue
                y = x ^ s
                lbl = distinct_labels[label_index]
                label_index += 1
                mapping[x] = lbl
                mapping[y] = lbl
                seen.add(x)
                seen.add(y)
        return mapping

    # output
    print(T)
    for n, s in cases:
        print()
        f = generate_f(n, s)
        # print n and all f entries
        line = [str(n)] + [str(val) for val in f]
        print(' '.join(line))

if __name__ == "__main__":
    main()
