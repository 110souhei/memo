# Grover の検索アルゴリズムを Qiskit で実装するモジュール

import math
from typing import List, Tuple, Optional

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def grover_oracle(n: int, marked: List[int]) -> QuantumCircuit:
    """Return a circuit that flips the phase of each marked basis state."""
    qc = QuantumCircuit(n)
    for m in marked:
        if n == 1:
            # One‑qubit special case
            if (m >> 0) & 1 == 0:
                qc.x(0)
                qc.z(0)
                qc.x(0)
            else:  # m == 1
                qc.z(0)
        else:
            # Flip the qubits that correspond to 0 bits of m
            bits_to_x = [i for i in range(n) if ((m >> i) & 1) == 0]
            for i in bits_to_x:
                qc.x(i)
            # Multi‑controlled Z using H, MCX, H on the last qubit
            qc.h(n - 1)
            qc.mcx(list(range(n - 1)), n - 1)
            qc.h(n - 1)
            # Restore the qubits to their original state
            for i in bits_to_x:
                qc.x(i)
    return qc


def diffuser(n: int) -> QuantumCircuit:
    """Return the Grover diffuser circuit."""
    qc = QuantumCircuit(n)
    # Apply H and X to all qubits
    qc.h(range(n))
    qc.x(range(n))
    # Multi‑controlled Z
    if n == 1:
        qc.z(0)
    else:
        qc.h(n - 1)
        qc.mcx(list(range(n - 1)), n - 1)
        qc.h(n - 1)
    # Reverse the H and X
    qc.x(range(n))
    qc.h(range(n))
    return qc


def grover_iterations(n: int, m: int) -> int:
    """Return the optimal number of Grover iterations."""
    theta = math.asin(math.sqrt(m / (2 ** n)))
    return math.floor(math.pi / (4 * theta))


def grover_circuit(n: int, marked: List[int], k: int) -> QuantumCircuit:
    """Build the full Grover circuit with k iterations."""
    qc = QuantumCircuit(n)
    qc.h(range(n))
    for _ in range(k):
        qc.append(grover_oracle(n, marked), qc.qubits)
        qc.append(diffuser(n), qc.qubits)
    return qc


def grover_search(n: int, marked: List[int], k: Optional[int] = None) -> Tuple[int, float]:
    """Run Grover search and return the iteration count and total success probability."""
    if k is None:
        k = grover_iterations(n, len(marked))
    qc = grover_circuit(n, marked, k)
    state = Statevector.from_label("0" * n).evolve(qc)
    probs = state.probabilities()
    total_prob = sum(probs[m] for m in marked)
    return k, total_prob
