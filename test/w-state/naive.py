# ブラストフォースで |W_n> と |GHZ_n> のベクトルを直接計算する
import sys, math

def main() -> None:
    data = sys.stdin.read().split()
    if not data:
        return
    T = int(data[0])
    ns = list(map(int, data[1:1+T]))
    out = []

    for case_idx, n in enumerate(ns):
        inv_sqrt_n = 1.0 / math.sqrt(n)      # 1/√n
        # |W_n> amplitudes (indices with exactly one 1)
        for i in range(1 << n):
            if bin(i).count('1') == 1:
                out.append(f'{i} {inv_sqrt_n:.9f} 0.000000000')
        # 空行で区切る
        out.append('')
        inv_sqrt_2 = 1.0 / math.sqrt(2)      # 1/√2
        # |GHZ_n> amplitudes (two basis states)
        out.append(f'0 {inv_sqrt_2:.9f} 0.000000000')
        out.append(f'{(1 << n) - 1} {inv_sqrt_2:.9f} 0.000000000')
        if case_idx != len(ns) - 1:
            out.append('')

    sys.stdout.write('\n'.join(out))

if __name__ == "__main__":
    main()
