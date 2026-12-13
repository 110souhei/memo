#!/usr/bin/env python3
# 逐次的に Trotter シミュレーションを直接行うブートストラップ

import sys
import numpy as np

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []

    for _ in range(T):
        op = int(next(it))
        n = int(next(it))
        J = float(next(it))
        h = float(next(it))
        t = float(next(it))
        steps = int(next(it))

        dt = t / steps
        Nsize = 1 << n
        vec = np.zeros(Nsize, dtype=complex)
        vec[0] = 1.0  # |0...0>

        # Pre‑compute diagonal phase due to ZZ coupling
        k_arr = np.arange(Nsize, dtype=int)
        z = 1 - 2 * ((k_arr[:, None] >> np.arange(n)) & 1)  # shape (Nsize, n)
        zz = (z[:, :-1] * z[:, 1:]).sum(axis=1)            # sum z_i z_{i+1}
        phase = np.exp(1j * J * dt * zz)

        # Operator for X field on each qubit
        c = np.cos(h * dt)
        s = np.sin(h * dt)
        M = np.array([[c, 1j * s], [1j * s, c]], dtype=complex)

        # Build N tensor power of M
        Nmat = M
        for _ in range(n - 1):
            Nmat = np.kron(Nmat, M)

        # Apply the Trotter steps
        for _ in range(steps):
            vec = vec * phase
            vec = Nmat.dot(vec)

        # Global phase adjustment: first amplitude within 1e-6 of the largest magnitude becomes real‑positive
        mag = np.abs(vec)
        maxmag = mag.max()
        idx = np.where(mag >= maxmag - 1e-6)[0][0]
        a = vec[idx]
        phase_factor = np.exp(-1j * np.angle(a))
        vec *= phase_factor

        if op == 0:  # output state amplitudes
            for amp in vec:
                out_lines.append(f'{amp.real:.9f} {amp.imag:.9f}')
        else:        # output magnetization
            probs = np.abs(vec) ** 2
            sum_z = 0.0
            for i in range(n):
                z_i = 1 - 2 * ((k_arr >> i) & 1)
                sum_z += (probs * z_i).sum()
            mag_expect = sum_z / n
            out_lines.append(f'{mag_expect:.9f}')

    sys.stdout.write('\n'.join(out_lines))

if __name__ == '__main__':
    main()
