import importlib.util, os, sys
LIB = '../../Quantum/state-preparation.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

import numpy as np

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    for _ in range(T):
        n = int(next(it))
        N = 1 << n
        target = np.empty(N, dtype=complex)
        for i in range(N):
            re = float(next(it)); im = float(next(it))
            target[i] = complex(re, im)
        prepared = lib.prepared_amplitudes(target)
        fidelity = abs(np.vdot(target, prepared))**2
        # Output prepared amplitudes
        for amp in prepared:
            print(f'{amp.real:.9f} {amp.imag:.9f}')
        # Output fidelity
        print(f'{fidelity:.9f}')

if __name__ == "__main__":
    main()
