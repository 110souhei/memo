import importlib.util, os, sys
import numpy as np

LIB = '../../Quantum/hadamard-test.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    results = []
    for _ in range(T):
        # There may be an empty line before each case; it produces no tokens
        m = int(data[idx]); idx += 1
        dim = 1 << m
        U = np.empty((dim, dim), dtype=complex)
        for i in range(dim):
            for j in range(dim):
                real = float(data[idx]); imag = float(data[idx+1]); idx += 2
                U[i, j] = complex(real, imag)
        psi = np.empty(dim, dtype=complex)
        for i in range(dim):
            real = float(data[idx]); imag = float(data[idx+1]); idx += 2
            psi[i] = complex(real, imag)
        real_part, imag_part = lib.hadamard_test(U, psi)
        results.append((real_part, imag_part))
    for r, i in results:
        print(f'{r:.12g} {i:.12g}')

if __name__ == '__main__':
    main()
