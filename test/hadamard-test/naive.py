# 直感的に行列積で期待値を計算するブラウントフォース
import sys, numpy as np

data = sys.stdin.read().split()
i = 0
t = int(data[i]); i += 1
for _ in range(t):
    # skip blanks automatically
    m = int(data[i]); i += 1
    n = 1 << m
    U = np.empty((n, n), dtype=complex)
    for r in range(n):
        for c in range(n):
            re = float(data[i]); i += 1
            im = float(data[i]); i += 1
            U[r, c] = re + 1j * im
    psi = np.empty(n, dtype=complex)
    for r in range(n):
        re = float(data[i]); i += 1
        im = float(data[i]); i += 1
        psi[r] = re + 1j * im
    exp_val = psi.conj().dot(U.dot(psi))
    print(f"{exp_val.real:.9f} {exp_val.imag:.9f}")
