# 量子テレポーテーション：遅延測定版を実装

from __future__ import annotations

import numpy as np
from typing import List, Tuple

from qiskit.circuit import QuantumCircuit
from qiskit.quantum_info import Statevector


def teleport_circuit() -> QuantumCircuit:
    """
    Build a 3-qubit deferred-measurement teleportation circuit.

    Qubit ordering (little-endian):
        q0 : source qubit |ψ⟩
        q1 : Bell ancilla
        q2 : destination qubit

    The circuit implements the standard teleportation protocol without
    explicit measurements; instead, the corrections are applied as
    controlled gates on the teleportation target qubit.
    """
    qc = QuantumCircuit(3, name="teleport_deferred")

    # Entangling Bell pair between q1 and q2
    qc.h(1)
    qc.cx(1, 2)

    # Bell measurement step (in deferred form)
    qc.cx(0, 1)
    qc.h(0)

    # Deferred corrections: controlled operations on q2
    qc.cx(1, 2)   # equivalent to X correction conditional on q1 = 1
    qc.cz(0, 2)   # equivalent to Z correction conditional on q0 = 1

    return qc


def _partial_trace_qubit2(state: np.ndarray) -> np.ndarray:
    """
    Compute the reduced density matrix of the most significant qubit (q2)
    by tracing out q0 and q1 from the 3-qubit pure state.

    Parameters
    ----------
    state : np.ndarray
        1‑D array of length 8 representing the statevector.

    Returns
    -------
    np.ndarray
        2×2 density matrix of qubit q2.
    """
    rho = np.zeros((2, 2), dtype=complex)

    for i0 in (0, 1):      # qubit 0
        for i1 in (0, 1):  # qubit 1
            for a in (0, 1):  # qubit 2 in final index a
                for b in (0, 1):
                    idx_a = i0 + (i1 << 1) + (a << 2)
                    idx_b = i0 + (i1 << 1) + (b << 2)
                    rho[a, b] += state[idx_a] * np.conj(state[idx_b])
    return rho


def teleport(alpha: complex, beta: complex) -> Tuple[np.ndarray, List[float]]:
    """
    Teleport the state |ψ⟩ = α|0⟩ + β|1⟩ from q0 to q2 using the deferred
    measurement circuit, and return the resulting density matrix on q2
    together with the probabilities of each of the four Bell measurement
    outcomes on qubits q0 and q1.

    Parameters
    ----------
    alpha, beta : complex
        Coefficients of the input qubit state.  They will be normalized.

    Returns
    -------
    Tuple[np.ndarray, List[float]]
        * 2×2 density matrix of qubit q2 after teleportation.
        * List of four measurement outcome probabilities for
          (q0, q1) with index = q0 + 2*q1.
    """
    # Normalise the input state
    norm = np.sqrt(abs(alpha)**2 + abs(beta)**2)
    psi = np.array([alpha, beta], dtype=complex) / norm

    # Build initial 3‑qubit state |00⟩ ⊗ |ψ⟩
    zero = np.array([1.0, 0.0], dtype=complex)
    init_state_vec = np.kron(zero, np.kron(zero, psi))

    # Evolve with the teleportation circuit
    qc = teleport_circuit()
    final_sv = Statevector(init_state_vec).evolve(qc)

    # Reduced density matrix on qubit q2
    rho_q2 = _partial_trace_qubit2(final_sv.data)

    # Probabilities for measurement outcomes on q0 and q1
    probs = final_sv.probabilities(qargs=[0, 1]).tolist()

    return rho_q2, probs
