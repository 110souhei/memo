# Bernstein-Vazirani アルゴリズム: 秘密のビット列 s をオラクルへの 1 回の問い合わせで求める
import numpy as np
from typing import Tuple

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def bv_oracle(n: int, s: int, b: int = 0) -> QuantumCircuit:
    """
    Construct the oracle circuit for the Bernstein–Vazirani problem.

    Parameters
    ----------
    n : int
        Number of input qubits (the x register).
    s : int
        Secret string, 0 <= s < 2^n.
    b : int, default 0
        Additional parity bit. If b = 1 an X gate is applied to the target.

    Returns
    -------
    QuantumCircuit
        (n+1)-qubit circuit : |x>|y> → |x>|y ⊕ f(x)> with
        f(x) = (popcount(s & x) + b) mod 2.
    """
    qc = QuantumCircuit(n + 1)
    # CNOT from each input qubit set in s to the target qubit
    for i in range(n):
        if (s >> i) & 1:
            qc.cx(i, n)
    # Extra X for b = 1
    if b & 1:
        qc.x(n)
    return qc


def bernstein_vazirani(n: int, s: int, b: int = 0) -> Tuple[int, float]:
    """
    Run the Bernstein–Vazirani algorithm symbolically on a state‑vector simulator.

    Parameters
    ----------
    n : int
        Number of input qubits.
    s : int
        Secret string.
    b : int, default 0
        Extra parity bit.

    Returns
    -------
    Tuple[int, float]
        The most likely integer value read from the input register and its probability.
    """
    qc = QuantumCircuit(n + 1)

    # Prepare target qubit in |- >: X followed by H
    qc.x(n)
    qc.h(n)

    # Hadamard on all input qubits
    for i in range(n):
        qc.h(i)

    # Oracle
    qc.append(bv_oracle(n, s, b), list(range(n + 1)))

    # Hadamard on all input qubits again
    for i in range(n):
        qc.h(i)

    # Exact simulation with statevector
    sv = Statevector.from_label('0' * (n + 1)).evolve(qc)

    # Marginal probabilities for input qubits 0..n-1
    probs = sv.probabilities(qargs=list(range(n)))
    # Find the most probable outcome
    max_index = int(np.argmax(probs))
    max_prob = probs[max_index]
    return max_index, max_prob
