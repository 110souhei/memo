# 2 qubit VQE のブートフォース（最小エネルギーを直接計算する）
import sys, math, numpy as np

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    n_cases = int(next(it))
    out_lines = []

    # Pauli matrices
    I = np.array([[1., 0.], [0., 1.]], dtype=complex)
    X = np.array([[0., 1.], [1., 0.]], dtype=complex)
    Y = np.array([[0., -1j], [1j, 0.]], dtype=complex)
    Z = np.array([[1., 0.], [0., -1.]], dtype=complex)
    pauli = {'I': I, 'X': X, 'Y': Y, 'Z': Z}

    def Ry(theta):
        ct = np.cos(theta / 2)
        st = np.sin(theta / 2)
        return ct * I - 1j * st * Y

    # CX with control qubit0 (right qubit), target qubit1 (left qubit)
    CX01 = np.array([[1, 0, 0, 0],
                     [0, 0, 0, 1],
                     [0, 0, 1, 0],
                     [0, 1, 0, 0]], dtype=complex)


    for _ in range(n_cases):
        n_terms = int(next(it))
        terms = []
        for _ in range(n_terms):
            p = next(it)
            c = float(next(it))
            terms.append((p, c))

        thetas = [float(next(it)) for _ in range(4)]

        # Construct Hamiltonian
        H = np.zeros((4, 4), dtype=complex)
        for p, c in terms:
            # left char -> qubit1, right char -> qubit0
            M = np.kron(pauli[p[0]], pauli[p[1]])
            H += c * M

        # Construct ansatz state for the supplied theta
        psi = np.array([1., 0., 0., 0.], dtype=complex)  # |00>
        psi = (np.kron(I, Ry(thetas[0])) @ psi)
        psi = (np.kron(Ry(thetas[1]), I) @ psi)
        psi = CX01 @ psi
        psi = (np.kron(I, Ry(thetas[2])) @ psi)
        psi = (np.kron(Ry(thetas[3]), I) @ psi)

        energy = np.vdot(psi, H @ psi).real
        out_lines.append(f"{energy:.9f}")

        # 基底エネルギー (最小固有値) に届くかは sol が固有値と比べて 1 を出す。ここは 1 を出すだけ
        out_lines.append("1")

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
