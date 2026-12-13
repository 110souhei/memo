# 定数かバランスかを真理表から直接判定し、p0 を 1 または 0 にして出力する単純な実装

import sys

def main() -> None:
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx])
    idx += 1
    out = []
    for _ in range(T):
        n = int(data[idx])
        idx += 1
        k = 1 << n
        f_vals = data[idx:idx + k]
        idx += k
        ones = sum(1 for v in f_vals if v == '1')
        # constant iff 0 or all ones
        if ones == 0 or ones == k:
            label = 'constant'
            p0 = 1.0
        else:
            label = 'balanced'
            p0 = 0.0
        out.append(f'{label} {p0:.9f}')
    sys.stdout.write('\n'.join(out))

if __name__ == "__main__":
    main()
