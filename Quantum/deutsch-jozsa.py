# Deutsch-Jozsa アルゴリズムの実装

from typing import List, Tuple

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def dj_oracle(n: int, f: List[int]) -> QuantumCircuit:
    """
    Phase oracle |x> → (-1)^{f[x]} |x>.

    For every x with f[x] = 1:
        - X on qubits where the bit of x is 0
        - Multi‑controlled Z on all n qubits (H – MCX – H on the last qubit,
          or just Z when n = 1)
        - X on qubits where the bit of x is 0 again.
    """
    if len(f) != 1 << n:
        raise ValueError("Truth table f must have length 2**n.")
    if any(v not in (0, 1) for v in f):
        raise ValueError("All values of f must be 0 or 1.")

    qc = QuantumCircuit(n)

    for value, bit in enumerate(f):
        if bit == 1:
            zeros = [q for q in range(n) if ((value >> q) & 1) == 0]
            for q in zeros:
                qc.x(q)
            if n == 1:
                qc.z(0)
            else:
                qc.h(n - 1)
                qc.mcx(list(range(n - 1)), n - 1)
                qc.h(n - 1)
            for q in zeros:
                qc.x(q)

    return qc


def deutsch_jozsa_circuit(n: int, f: List[int]) -> QuantumCircuit:
    """
    Complete Deutsch‑Jozsa circuit without ancilla or measurement.
    """
    qc = QuantumCircuit(n)
    qc.h(range(n))
    qc.append(dj_oracle(n, f), range(n))
    qc.h(range(n))
    return qc


def deutsch_jozsa(n: int, f: List[int]) -> Tuple[str, float]:
    """
    Simulate the Deutsch‑Jozsa algorithm and return its result.

    Returns ('constant', p0) if the probability that all qubits are 0 is > 0.5,
    otherwise ('balanced', p0).
    """
    qc = deutsch_jozsa_circuit(n, f)
    sv = Statevector.from_label("0" * n).evolve(qc)
    p0 = sv.probabilities()[0]
    kind = "constant" if p0 > 0.5 else "balanced"
    return kind, p0
