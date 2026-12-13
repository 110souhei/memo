# SIMON アルゴリズム (Qiskit で実装)

from typing import List
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def simon_oracle(n: int, f: List[int]) -> QuantumCircuit:
    """
    Build the oracle for Simon's problem.

    Args:
        n: number of qubits in each of the x and y registers.
        f: list of length 2**n representing the function f.

    Returns:
        A QuantumCircuit acting on 2n qubits such that
        |x⟩|y⟩ -> |x⟩|y ⊕ f(x)⟩.
    """
    size = 2 * n
    qc = QuantumCircuit(size)

    for x in range(1 << n):
        # Invert controls for bits where x has 0
        for i in range(n):
            if ((x >> i) & 1) == 0:
                qc.x(i)

        fx = f[x]
        for j in range(n):
            if (fx >> j) & 1:
                qc.mcx(list(range(n)), n + j, mode="noancilla")

        # Revert the control inversions
        for i in range(n):
            if ((x >> i) & 1) == 0:
                qc.x(i)

    return qc


def simon_outcomes(n: int, f: List[int]) -> List[int]:
    """
    Run Simon's algorithm once and return the x‑register values
    that appear with non‑zero probability.

    Args:
        n: number of qubits in each register.
        f: function table.

    Returns:
        A sorted list of integers y for which the marginal probability
        of observing y in the x register is > 1e-9.
    """
    qc = QuantumCircuit(2 * n)

    # Hadamard on x register
    for q in range(n):
        qc.h(q)

    qc.append(simon_oracle(n, f), range(2 * n))

    # Hadamard again on x register
    for q in range(n):
        qc.h(q)

    state = Statevector.from_label("0" * (2 * n)).evolve(qc)
    probs = state.probabilities(qargs=list(range(n)))

    outcomes = [y for y, p in enumerate(probs) if p > 1e-9]
    outcomes.sort()
    return outcomes


def simon(n: int, f: List[int]) -> int:
    """
    Determine the hidden string s from the outcome set of Simon's algorithm.

    Args:
        n: number of qubits in each register.
        f: function table.

    Returns:
        0 if s = 0, otherwise the unique non‑zero integer s that satisfies
        s · y = 0 (mod 2) for all outcome vectors y.
    """
    outcomes = simon_outcomes(n, f)
    if not outcomes:
        return 0

    rows = outcomes.copy()
    m = len(rows)
    pivot_cols: List[int] = []

    r = 0
    for c in range(n):
        pivot = None
        for i in range(r, m):
            if (rows[i] >> c) & 1:
                pivot = i
                break
        if pivot is None:
            continue

        # Swap pivot into row r
        rows[r], rows[pivot] = rows[pivot], rows[r]
        pivot_cols.append(c)

        # Eliminate other rows
        for i in range(m):
            if i != r and ((rows[i] >> c) & 1):
                rows[i] ^= rows[r]
        r += 1

    rank = len(pivot_cols)
    if rank == n:
        return 0

    # rank == n-1: exactly one free variable
    free_cols = [c for c in range(n) if c not in pivot_cols]
    assert len(free_cols) == 1
    free = free_cols[0]

    s_bits = 0
    for idx, pivot_col in enumerate(pivot_cols):
        row = rows[idx]
        s_bits |= ((row >> free) & 1) << pivot_col
    s_bits |= 1 << free

    return s_bits


__all__ = ["simon_oracle", "simon_outcomes", "simon"]
