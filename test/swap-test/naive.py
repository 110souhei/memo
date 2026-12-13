# test/swap-test/naive.py
# 直感的に<psi|phi> のオーバーラップを計算し、swap test の答えを出力
import sys, numpy as np

data = sys.stdin.read().split()
i = 0
T = int(data[i]); i += 1
out_lines = []
for _ in range(T):
    m = int(data[i]); i += 1
    N = 1 << m
    # read psi
    psi = []
    for _ in range(N):
        real = float(data[i]); imag = float(data[i + 1]); i += 2
        psi.append(complex(real, imag))
    # read phi
    phi = []
    for _ in range(N):
        real = float(data[i]); imag = float(data[i + 1]); i += 2
        phi.append(complex(real, imag))
    psi = np.array(psi)
    phi = np.array(phi)
    ip = np.vdot(psi, phi)           # <psi|phi>
    overlap = abs(ip) ** 2
    p0 = (1 + overlap) / 2
    out_lines.append(f'{p0:.9f} {overlap:.9f}')
print('\n'.join(out_lines))
