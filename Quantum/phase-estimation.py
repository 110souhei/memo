# Quantum Phase Estimation実装 (Qiskit 2.x, Statevectorを用いたシミュレーション)
import numpy as np
from qiskit import QuantumCircuit
from qiskit.circuit.library import UnitaryGate
from qiskit.quantum_info import Statevector


def _inverse_qft(circ: QuantumCircuit, qubits: list[int]) -> None:
    """Inverse QFT on given qubits using h, cp and swap gates."""
    n = len(qubits)
    for j in reversed(range(n)):
        circ.h(qubits[j])
        for k in range(j - 1, -1, -1):
            theta = -np.pi / 2 ** (j - k)
            circ.cp(theta, qubits[k], qubits[j])
    for j in range(n // 2):
        circ.swap(qubits[j], qubits[n - 1 - j])


def phase_estimation_circuit(t: int, u: np.ndarray) -> QuantumCircuit:
    """
    Create the quantum phase estimation circuit.

    Args:
        t: Number of counting qubits (0 .. t-1).
        u: Unitary matrix of size 2^m × 2^m.

    Returns:
        QuantumCircuit implementing phase estimation on the counting register.
    """
    m = int(np.log2(u.shape[0]))
    n_qubits = t + m
    qc = QuantumCircuit(n_qubits)

    # Hadamards on counting qubits
    for j in range(t):
        qc.h(j)

    target = list(range(t, t + m))

    # Controlled powers of U
    for j in range(t):
        exp = 2 ** j
        gate = UnitaryGate(np.linalg.matrix_power(u, exp)).control(1)
        qc.append(gate, [j] + target)

    # Inverse QFT on counting qubits
    _inverse_qft(qc, list(range(t)))

    return qc


def phase_distribution(t: int, u: np.ndarray, psi: np.ndarray) -> np.ndarray:
    """
    Compute the probabilities of all outcomes of the counting register.

    Args:
        t: Number of counting qubits.
        u: Unitary matrix (2^m × 2^m).
        psi: Statevector of the target register (length 2^m).

    Returns:
        Array of length 2^t containing the probabilities of each counting state.
    """
    qc = phase_estimation_circuit(t, u)

    m = int(np.log2(u.shape[0]))
    zero_counters = np.array([1] + [0] * (2 ** t - 1), dtype=complex)
    full_state = np.kron(psi, zero_counters)  # target first, then counters

    final_sv = Statevector(full_state).evolve(qc)
    return final_sv.probabilities(qargs=list(range(t)))


def estimate_phase(t: int, u: np.ndarray, psi: np.ndarray) -> float:
    """
    Estimate the phase from the dominant probability peak.

    Args:
        t: Number of counting qubits.
        u: Unitary matrix (2^m × 2^m).
        psi: Statevector of the target register.

    Returns:
        Estimated phase as a float in [0, 1).
    """
    probs = phase_distribution(t, u, psi)
    idx = np.argmax(probs)  # first index in case of ties
    return idx / float(2 ** t)
