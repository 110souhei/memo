# W 状態と GHZ 状態を基本ゲートだけで作る回路
import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector
from qiskit.circuit.library import RYGate
from typing import Iterable

def w_state_circuit(n: int) -> QuantumCircuit:
    """Return quantum circuit preparing |W_n> from |0...0>.
    n must be between 1 and 8 inclusive."""
    if not (1 <= n <= 8):
        raise ValueError("n must be between 1 and 8, inclusive.")
    qc = QuantumCircuit(n)
    qc.x(0)  # initial excitation on qubit 0
    for k in range(n - 1):
        theta = 2 * np.arccos(np.sqrt(1 / (n - k)))
        ry_gate = RYGate(theta)
        # Controlled RY with qubit k as control and k+1 as target
        cry_gate = ry_gate.control()
        qc.append(cry_gate, [k, k + 1])
        qc.cx(k + 1, k)
    return qc

def w_state(n: int) -> np.ndarray:
    """Return statevector of |W_n>."""
    qc = w_state_circuit(n)
    sv = Statevector.from_label('0' * n).evolve(qc)
    return sv.data

def ghz_circuit(n: int) -> QuantumCircuit:
    """Return quantum circuit preparing GHZ state for n qubits.
    n must be at least 1."""
    if n < 1:
        raise ValueError("n must be at least 1.")
    qc = QuantumCircuit(n)
    qc.h(0)
    for i in range(n - 1):
        qc.cx(i, i + 1)
    return qc

def ghz_state(n: int) -> np.ndarray:
    """Return statevector of |GHZ_n>."""
    qc = ghz_circuit(n)
    sv = Statevector.from_label('0' * n).evolve(qc)
    return sv.data
