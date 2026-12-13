import importlib.util, os, sys
import numpy as np

LIB = '../../Quantum/deutsch-jozsa.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

data = sys.stdin.read().split()
idx = 0
T = int(data[idx]); idx += 1
for _ in range(T):
    n = int(data[idx]); idx += 1
    size = 1 << n
    f = [int(data[idx + i]) for i in range(size)]
    idx += size
    kind, p0 = lib.deutsch_jozsa(n, f)
    print(f"{kind} {p0:.9f}")
