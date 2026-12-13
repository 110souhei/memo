import importlib.util, os, sys, numpy as np

LIB = '../../Quantum/vqe.py'
_spec = importlib.util.spec_from_file_location(
    'lib',
    os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

# Pauli matrices for ground‑state calculation
I = np.array([[1., 0.], [0., 1.]], dtype=complex)
X = np.array([[0., 1.], [1., 0.]], dtype=complex)
Y = np.array([[0., -1j], [1j, 0.]], dtype=complex)
Z = np.array([[1., 0.], [0., -1.]], dtype=complex)
_pauli = {'I': I, 'X': X, 'Y': Y, 'Z': Z}

def min_eigenvalue(terms):
    """Return the smallest eigenvalue of the 4x4 Hamiltonian matrix."""
    H = np.zeros((4, 4), dtype=complex)
    for p, c in terms:
        H += c * np.kron(_pauli[p[0]], _pauli[p[1]])
    eigs = np.linalg.eigvals(H).real
    return float(np.min(eigs))

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    n_cases = int(next(it))
    results = []

    for _ in range(n_cases):
        m = int(next(it))
        terms = []
        for _ in range(m):
            p = next(it)
            c = float(next(it))
            terms.append((p, c))
        # consume theta values
        thetas = [float(next(it)) for _ in range(4)]

        from qiskit import QuantumCircuit
        if not isinstance(lib.ansatz(thetas), QuantumCircuit):   # 回路を作らずに数値計算でごまかしていないか
            print('BAD ansatz does not return a QuantumCircuit'); return
        # Energy of the supplied trial state
        energy_val = lib.energy(terms, thetas)

        # Ground‑state energy
        eig_val = min_eigenvalue(terms)
        vqe_val = lib.vqe(terms)

        results.append(energy_val)
        results.append((eig_val, vqe_val))

    out_lines = []
    it_res = iter(results)
    for val in it_res:
        out_lines.append(f'{val:.9f}')
        eig_val, vqe_val = next(it_res)
        if abs(vqe_val - eig_val) < 1e-6:
            out_lines.append('1')
        else:
            out_lines.append(f'{vqe_val:.9f} {eig_val:.9f}')

    sys.stdout.write('\n'.join(out_lines))

if __name__ == '__main__':
    main()
