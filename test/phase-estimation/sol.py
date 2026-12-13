# test/phase-estimation/sol.py
import importlib.util, os, sys, math
LIB = '../../Quantum/phase-estimation.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

import numpy as np

data = sys.stdin.read().strip().split()
idx = 0
T = int(data[idx]); idx += 1

out_lines = []
for _ in range(T):
    t   = int(data[idx]); idx += 1
    phi0 = float(data[idx]); idx += 1
    phi1 = float(data[idx]); idx += 1
    theta = float(data[idx]); idx += 1

    # Rotation matrix V (real 2x2 orthogonal)
    c = np.cos(theta)
    s = np.sin(theta)
    V = np.array([[c, -s], [s, c]], dtype=complex)

    # Unitary U = V diag(exp(2πi φ0), exp(2πi φ1)) V^T
    diag = np.array([[np.exp(2j * np.pi * phi0), 0],
                     [0,                         np.exp(2j * np.pi * phi1)]], dtype=complex)
    u = V @ diag @ V.T

    # Target state ψ = V |0> = first column of V
    psi = V[:, 0]

    probs = lib.phase_distribution(t, u, psi).round(12)  # small rounding to avoid tiny negatives
    phase = lib.estimate_phase(t, u, psi)

    # Append probabilities
    for p in probs:
        p = p if p > 0 else 0.0  # guard against negative zeros
        out_lines.append(f'{p.real:.9f}')
    out_lines.append(f'{phase:.9f}')

print('\n'.join(out_lines))
