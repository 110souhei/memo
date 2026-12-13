# QAOA (p = 1) による MaxCut: 期待カット値とパラメータのグリッド探索
# 最大カット問題の QAOA p=1 を実装
import math
from typing import List, Tuple

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def qaoa_circuit(
    n: int,
    edges: List[Tuple[int, int]],
    gamma: float,
    beta: float,
) -> QuantumCircuit:
    """
    Build the QAOA circuit for the Max‑Cut problem with p=1.

    The circuit consists of:
        - Hadamard on every qubit,
        - For each edge (u, v) the phase‑gate pattern:
                CX(u, v) → RZ(2·γ) on v → CX(u, v)
        - RX(2·β) on every qubit.

    The returned QuantumCircuit contains only the supported gate set.
    """
    qc = QuantumCircuit(n)

    # H on all qubits
    for q in range(n):
        qc.h(q)

    # Phase‑gate pattern for each edge
    for u, v in edges:
        qc.cx(u, v)
        qc.rz(2 * gamma, v)
        qc.cx(u, v)

    # RX layers
    for q in range(n):
        qc.rx(2 * beta, q)

    return qc


def expected_cut(
    n: int,
    edges: List[Tuple[int, int]],
    gamma: float,
    beta: float,
) -> float:
    """
    Compute the expected cut value for the QAOA state.

    The expectation is computed exactly using the Statevector and the
    cut size obtained from each basis state.

    Parameters
    ----------
    n : int
          Number of qubits / vertices.
    edges : List[Tuple[int, int]]
          Edge list for the Max‑Cut graph.
    gamma : float
            QAOA parameter γ.
    beta : float
           QAOA parameter β.

    Returns
    -------
    float
           Expected cut value.
    """
    # Build statevector
    base_state = Statevector.from_label("0" * n)
    circ = qaoa_circuit(n, edges, gamma, beta)
    final_state = base_state.evolve(circ)

    probs = final_state.probabilities()  # array length 2**n

    # Pre‑compute cut sizes for all states
    expected = 0.0
    for idx, p in enumerate(probs):
        cut_size = 0
        for u, v in edges:
            bu = (idx >> u) & 1
            bv = (idx >> v) & 1
            if bu != bv:
                cut_size += 1
        expected += p * cut_size

    return expected


def qaoa_grid(n: int, edges: List[Tuple[int, int]], k: int) -> Tuple[float, float, float]:
    """
    Brute‑force search over a grid of γ and β values.

    gamma = π·i / k
    beta  = π·j / (2k)
    with 0 ≤ i, j < k.

    The best (expected cut, γ, β) is returned.  A tie (difference ≤ 1e‑9)
    keeps the previously stored optimum.

    Parameters
    ----------
    n : int
          Number of qubits / vertices.
    edges : List[Tuple[int, int]]
          Edge list for the Max‑Cut graph.
    k : int
        Grid resolution (>= 2).

    Returns
    -------
    Tuple[float, float, float]
        (best_expected_cut, best_gamma, best_beta)
    """
    best_val: float = -1.0
    best_gamma: float = 0.0
    best_beta: float = 0.0
    eps = 1e-9

    for i in range(k):
        gamma = math.pi * i / k
        for j in range(k):
            beta = math.pi * j / (2 * k)
            val = expected_cut(n, edges, gamma, beta)
            if val > best_val + eps:
                best_val = val
                best_gamma = gamma
                best_beta = beta

    return best_val, best_gamma, best_beta
