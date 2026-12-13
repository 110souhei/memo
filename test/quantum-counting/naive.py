#!/usr/bin/env python3
# 量子カウントリングのブートストラップ計算
# すべてのテストケースで、正確な確率と推定マーク数を出力します
import sys, math
import numpy as np

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []

    for _ in range(T):
        n = int(next(it))
        t = int(next(it))
        k = int(next(it))
        marks = {int(next(it)) for _ in range(k)}

        dim = 1 << n           # 2^n
        N = 1 << t             # 2^t

        # ----------------- 量子操作の構築 -----------------
        # ハミルトニアン: |s> = (1/√dim)∑|x>
        invsqrt = 1.0 / math.sqrt(dim)
        s = np.full(dim, invsqrt, dtype=complex)

        # Oracle O: |x> -> -|x> if marked
        O = np.eye(dim, dtype=complex)
        for m in marks:
            O[m, m] = -1.0

        # Diffusion D = 2|s><s| - I
        D = 2.0 * np.outer(s, s) - np.eye(dim, dtype=complex)

        # Grover operator G = D @ O
        G = D @ O

        # ----------------- 固有状態と係数 -----------------
        eigvals, eigvecs = np.linalg.eig(G)
        # 正規化 (数値誤差対策)
        norms = np.linalg.norm(eigvecs, axis=0)
        eigvecs = eigvecs / norms

        # <e_j|s> for each eigenvector
        coeffs = eigvecs.conj().T @ s
        probs_j = np.abs(coeffs)**2
        phis = (np.angle(eigvals) / (2.0 * math.pi)) % 1.0

        # ----------------- P(y) の計算 -----------------
        P = np.zeros(N, dtype=float)
        ks = np.arange(N)
        for j in range(dim):
            if probs_j[j] == 0:
                continue
            theta = phis[j] - np.arange(N)/N            # shape (N,)
            # exp(2π i * theta * k) for all k and y
            exp_vals = np.exp(1j * 2*np.pi * np.outer(ks, theta))  # (N,N)
            S = exp_vals.sum(axis=0) / N                     # (N,)
            P += probs_j[j] * np.abs(S)**2

        # ----------------- 推定マーク数 -----------------
        y_star = int(np.argmax(P))        # tie→最小 y
        M_est = (1 << n) * (math.sin(math.pi * y_star / N) ** 2)

        # ----------------- 出力 -----------------
        probs_str = " ".join(f"{p:.9f}" for p in P)
        out_lines.append(probs_str)
        out_lines.append(f"{M_est:.6f}")

    print("\n".join(out_lines))

if __name__ == "__main__":
    main()
