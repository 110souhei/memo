#!/usr/bin/env python3
# 与えられた Grover テストケースを直接計算して出力するブートストラップ実装
import sys, math

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []

    for _ in range(T):
        op = next(it)
        if op == 'oracle':
            n = int(next(it)); m = int(next(it))
            # skip marked states
            for _ in range(m):
                next(it)
            out_lines.append(str(n + 1))
        elif op == 'diffuser':
            n = int(next(it))
            out_lines.append(str(n))
        elif op == 'iterations':
            n = int(next(it)); m = int(next(it))
            theta = math.asin(math.sqrt(m / (2 ** n)))
            k = math.floor(math.pi / (4 * theta))
            out_lines.append(str(int(k)))
        elif op == 'circuit':
            n = int(next(it)); m = int(next(it)); k = int(next(it))
            for _ in range(m):
                next(it)
            out_lines.append(str(n + 1))
        elif op == 'search':
            n = int(next(it)); m = int(next(it)); k = int(next(it))
            for _ in range(m):
                next(it)
            theta = math.asin(math.sqrt(m / (2 ** n)))
            if k == -1:
                k = math.floor(math.pi / (4 * theta))
            prob = math.sin((2 * k + 1) * theta) ** 2
            out_lines.append(f'{k} {prob:.12f}')
        else:
            raise ValueError(f'Unknown operation: {op}')

    print('\n'.join(out_lines))

if __name__ == '__main__':
    main()
