import importlib.util, os, sys, numpy as np
LIB = '../../Quantum/quantum-walk.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

data = sys.stdin.read().split()
it = iter(data)
T = int(next(it))
for _ in range(T):
    op = int(next(it))
    n = int(next(it))
    steps = int(next(it))
    if op == 1:
        qc = lib.walk_circuit(n, steps)
        gates = qc.size()
        print(gates)
    else:
        r0 = float(next(it)); i0 = float(next(it))
        r1 = float(next(it)); i1 = float(next(it))
        coin0 = (complex(r0, i0), complex(r1, i1))
        probs = lib.walk_distribution(n, steps, coin0)
        probs_real = np.real(probs)
        print(' '.join(f'{p:.9f}' for p in probs_real))
