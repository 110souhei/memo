import importlib.util, os, sys, numpy as np

LIB = '../../Quantum/bit-flip-code.py'
_spec = importlib.util.spec_from_file_location(
    'lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

data = sys.stdin.read().split()
idx = 0
T = int(data[idx]); idx += 1
out_lines = []
for _ in range(T):
    # Skip possible empty lines in original format (none after split)
    opid = int(data[idx]); idx += 1
    alpha_r = float(data[idx]); idx += 1
    alpha_i = float(data[idx]); idx += 1
    beta_r  = float(data[idx]); idx += 1
    beta_i  = float(data[idx]); idx += 1
    error_qubit = int(data[idx]); idx += 1
    theta = float(data[idx]); idx += 1

    alpha = alpha_r + 1j * alpha_i
    beta  = beta_r  + 1j * beta_i

    fidelity, probs = lib.bitflip(alpha, beta, error_qubit, theta)
    line = ' '.join(f'{x:.9f}' for x in [fidelity, *probs])
    out_lines.append(line)

print('\n'.join(out_lines))
