# 使い方: python gen.py <seed>
# 出力: 
#   行数: 先頭行に試験ケース数 T（5 ≦ T ≦ 12）。  
#   空行: 各ケースの前に1行の空白。  
#   ケース: 
#     行1: 正の整数 n (1 ≤ n ≤ 4) – qubit数。  
#     行2..行(2^n+1): 2^n 行。各行に実部と虚部の 2 本の実数を空白で区切って 12 有効数字で出力。  
#     これは状態ベクトルの amp[k] = real + 1j*imag （0 ≤ k < 2^n）で、入力配列は正規化済み。  
# 答え: 
#   sol.py と naive.py はそれぞれ次を出力：  
#     2^n 行: prepared_amplitudes の各要素の実部と虚部をそれぞれ 9 桁小数で書く。  
#     1 行: fidelity = |<target|prepared>|^2 を 9 桁小数で書く。  
#   すべての数は 9 桁小数（例: 0.123456789）で表記する。  

import random
import sys
import math

def random_complex(rng, zero_prob=0.2):
    if rng.random() < zero_prob:
        return 0+0j
    re = rng.uniform(-1, 1)
    im = rng.uniform(-1, 1)
    return complex(re, im)

def random_amplitudes(n, rng, zero_prob=0.2):
    N = 1 << n
    amps = [random_complex(rng, zero_prob) for _ in range(N)]
    if all(c == 0+0j for c in amps):
        amps[0] = 1+0j
    norm = math.sqrt(sum(abs(a)**2 for a in amps))
    return [a / norm for a in amps]

def equal_amplitudes(n):
    N = 1 << n
    val = 1 / math.sqrt(N)
    return [val for _ in range(N)]

def basis_state(n, idx):
    N = 1 << n
    return [1+0j if i==idx else 0+0j for i in range(N)]

def main():
    rng = random.Random(int(sys.argv[1]))
    T = rng.randint(5, 12)
    print(T)
    for i in range(T):
        print()  # empty line before case
        if i == 0:
            n = 1
            amps = basis_state(1, 0)
        elif i == 1:
            n = 1
            amps = basis_state(1, 1)
        elif i == 2:
            n = 2
            amps = equal_amplitudes(2)
        elif i == 3:
            n = 3
            amps = random_amplitudes(3, rng, zero_prob=0.3)
        elif i == 4:
            n = 4
            amps = random_amplitudes(4, rng, zero_prob=0.15)
        else:
            n = rng.randint(1, 4)
            # ensure variety
            choice = rng.randint(0, 3)
            if choice == 0:
                idx = rng.randint(0, (1 << n) - 1)
                amps = basis_state(n, idx)
            elif choice == 1:
                amps = equal_amplitudes(n)
            else:
                amps = random_amplitudes(n, rng, zero_prob=0.2)
        print(n)
        for a in amps:
            print(f'{a.real:.12g} {a.imag:.12g}')

if __name__ == '__main__':
    main()
