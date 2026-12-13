# test/quantum-walk/naive.py
# 量子歩行分布を古典的にシミュレートし、演算回路のゲート数も計算する
import sys
import numpy as np

def main():
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    H = np.array([[1, 1], [1, -1]], dtype=complex) / np.sqrt(2)

    for _ in range(T):
        op = int(data[idx]); idx += 1
        n = int(data[idx]); idx += 1
        steps = int(data[idx]); idx += 1

        if op == 1:
            # one step: H + n mcx + 2x + n mcx → 2n+3 gates
            print(steps * (2 * n + 3))
        else:
            c0r = float(data[idx]); idx += 1
            c0i = float(data[idx]); idx += 1
            c1r = float(data[idx]); idx += 1
            c1i = float(data[idx]); idx += 1
            c0 = complex(c0r, c0i)
            c1 = complex(c1r, c1i)

            N = 1 << n
            arr = np.zeros((N, 2), dtype=complex)
            # normalize the initial coin state
            norm = np.sqrt(abs(c0)**2 + abs(c1)**2)
            if norm == 0:
                raise ValueError("coin0 must not be the zero vector")
            arr[0] = np.array([c0, c1], dtype=complex) / norm

            for _ in range(steps):
                # Hadamard on the coin
                arr = arr @ H.T
                # Conditional shift: coin 0 → pos-1, coin 1 → pos+1
                new_arr = np.zeros_like(arr)
                idx_minus = (np.arange(N) - 1) % N
                idx_plus  = (np.arange(N) + 1) % N
                new_arr[idx_minus, 0] = arr[:, 0]
                new_arr[idx_plus,  1] = arr[:, 1]
                arr = new_arr

            probs = np.abs(arr[:, 0])**2 + np.abs(arr[:, 1])**2
            print(' '.join(f'{p:.9f}' for p in probs))

if __name__ == "__main__":
    main()
