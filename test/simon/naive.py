# シュミンの隠れ文字列 s を順調に見つけるだけの実装
import sys

def find_s(n: int, f: list[int]) -> int:
    size = 1 << n
    for t in range(1, size):
        ok = True
        for x in range(size):
            if f[x] != f[x ^ t]:
                ok = False
                break
        if ok:
            return t
    return 0

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    results = []
    for _ in range(T):
        n = int(next(it))
        size = 1 << n
        f = [int(next(it)) for _ in range(size)]
        s = find_s(n, f)
        results.append(str(s))
    sys.stdout.write("\n".join(results))

if __name__ == "__main__":
    main()
