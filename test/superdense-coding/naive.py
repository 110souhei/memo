# 量子状態ベクトルを直接計算して確率を出すブライン・フォース

import sys
import numpy as np

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    I2 = np.eye(2, dtype=complex)

    # 基本量子ゲート
    X = np.array([[0, 1], [1, 0]], dtype=complex)
    Z = np.array([[1, 0], [0, -1]], dtype=complex)
    H = np.array([[1, 1], [1, -1]], dtype=complex) / np.sqrt(2)

    # CNOT（control 0, target 1）正しい行列
    # little-endian: index = q0 + 2*q1
    CNOT = np.array([[1, 0, 0, 0],
                     [0, 0, 0, 1],
                     [0, 0, 1, 0],
                     [0, 1, 0, 0]], dtype=complex)

    for _ in range(T):
        m0 = int(next(it))
        m1 = int(next(it))
        theta = float(next(it))

        # 初期ベル対 |Φ+> = (|00>+|11>)/√2
        state = np.array([1/np.sqrt(2), 0, 0, 1/np.sqrt(2)], dtype=complex)

        # エンコード（q0）
        if m0 == 1:
            state = (np.kron(I2, Z) @ state)
        if m1 == 1:
            state = (np.kron(I2, X) @ state)

        # ノイズ：Rx(theta) on q0
        R = np.array([[np.cos(theta/2), -1j*np.sin(theta/2)],
                      [-1j*np.sin(theta/2), np.cos(theta/2)]], dtype=complex)
        state = (np.kron(I2, R) @ state)

        # デコード
        state = CNOT @ state
        state = (np.kron(I2, H) @ state)

        # 確率
        probs = np.abs(state)**2
        for p in probs:
            print(f'{p:.9f}')

if __name__ == "__main__":
    main()
