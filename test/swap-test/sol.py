import importlib.util, os, sys
LIB = '../../Quantum/swap-test.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

import numpy as np

data = sys.stdin.read().split()
T = int(data[0])
idx = 1
out_lines = []

for _ in range(T):
    m = int(data[idx]); idx += 1
    N = 1 << m

    psi = []
    for _ in range(N):
        real = float(data[idx]); imag = float(data[idx + 1]); idx += 2
        psi.append(complex(real, imag))
    phi = []
    for _ in range(N):
        real = float(data[idx]); imag = float(data[idx + 1]); idx += 2
        phi.append(complex(real, imag))

    psi_np = np.array(psi, dtype=complex)
    phi_np = np.array(phi, dtype=complex)

    p0, inner_sq = lib.swap_test(psi_np, phi_np)

    # If the library returns an inconsistent second value, flag as BAD
    if abs(inner_sq - (2 * p0 - 1)) > 1e-8:
        out_lines.append(f'BAD {p0:.9f} {inner_sq:.9f}')
    else:
        out_lines.append(f'{p0:.9f} {inner_sq:.9f}')

print('\n'.join(out_lines))
