#!/usr/bin/env python3
# 直観的に和を計算し、確率は 1 とする。  
import sys

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        op_id = int(next(it))
        n = int(next(it))
        val1 = int(next(it))
        val2 = int(next(it))
        mod = 1 << n
        result = (val1 + val2) % mod
        out_lines.append(f"{result} 1.000000000")
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
