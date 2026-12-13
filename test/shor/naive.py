# クラシカルなブルートフォースで順序を求め、2つの素因数を列挙する

import sys, math

def order_bruteforce(a: int, N: int) -> int:
    """最小の r>0 で a^r ≡ 1 (mod N) を探す."""
    r = 1
    while pow(a, r, N) != 1:
        r += 1
    return r

def factor_bruteforce(N: int) -> tuple[int, int]:
    """N の最小の素因数 p と N//p を返す."""
    for p in range(2, int(math.isqrt(N)) + 1):
        if N % p == 0:
            q = N // p
            # N は 2 つの異なる素因数を持つことが保証される
            return (p, q) if p < q else (q, p)
    # N が素数の場合（仕様上起こらないが安全策として）
    return (1, N)

def main():
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    out_lines = []
    for _ in range(T):
        op = int(data[idx]); idx += 1
        if op == 1:
            N = int(data[idx]); a = int(data[idx+1]); idx += 2
            out_lines.append(str(order_bruteforce(a, N)))
        else:  # op == 2
            N = int(data[idx]); idx += 1
            p, q = factor_bruteforce(N)
            out_lines.append(f"{p} {q}")
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
