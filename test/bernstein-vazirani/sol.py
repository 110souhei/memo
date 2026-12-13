import importlib.util, os, sys
import numpy as np

LIB = '../../Quantum/bernstein-vazirani.py'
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
    _ = int(data[idx]); idx += 1          # the leading 0
    n = int(data[idx]); idx += 1
    s = int(data[idx]); idx += 1
    b = int(data[idx]); idx += 1

    pred, prob = lib.bernstein_vazirani(n, s, b)
    if pred != s or abs(prob - 1.0) > 1e-9:
        out_lines.append(f"BAD {pred} {prob:.9f}")
    else:
        out_lines.append(f"{s} 1.000000000")

print("\n".join(out_lines))
