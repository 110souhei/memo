# Draper の QFT 加算器 (補助量子ビットなし) と定数加算器
# 2n-qubit の Draper adder (no ancilla) と n-qubit の定数付き adder
# さらにシミュレーション関数 add と add_constant を提供

import numpy as np
from typing import Tuple

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def _qft_circuit(qubits: list[int]) -> QuantumCircuit:
    """
    Little‑endian QFT circuit on the given qubits.
    Uses only h, cp and swap gates.  The circuit is equivalent to Qiskit's
    QFT class for the same qubit ordering.
    """
    n = len(qubits)
    qc = QuantumCircuit(n)
    for j in range(n - 1, -1, -1):
        qc.h(j)
        for k in range(j - 1, -1, -1):
            angle = np.pi / (2 ** (j - k))
            qc.cp(angle, j, k)
    for i in range(n // 2):
        qc.swap(i, n - 1 - i)
    return qc


def draper_adder_circuit(n: int) -> QuantumCircuit:
    """
    2n-qubit Draper adder.
    Input register |a> occupies qubits 0..n-1 (little‑endian),
    output register |b> occupies qubits n..2n-1 and becomes |(a+b) mod 2^n>.
    """
    qc = QuantumCircuit(2 * n)
    a_regs = list(range(n))
    b_regs = list(range(n, 2 * n))

    # QFT on b register
    qft_b = _qft_circuit(b_regs)
    qc.append(qft_b, b_regs)

    # Controlled phases to add a in Fourier basis
    for j in range(n):
        for k in range(n):
            if j + k < n:
                angle = 2 * np.pi * (2 ** (j + k)) / (2 ** n)
                qc.cp(angle, a_regs[j], b_regs[k])

    # Inverse QFT on b register
    inv_qft_b = qft_b.inverse()
    qc.append(inv_qft_b, b_regs)

    return qc


def constant_adder_circuit(n: int, c: int) -> QuantumCircuit:
    """
    n‑qubit adder that adds a classical constant c.
    Input register |b> becomes |(b+c) mod 2^n>.
    """
    qc = QuantumCircuit(n)
    regs = list(range(n))

    # QFT on b register
    qft_b = _qft_circuit(regs)
    qc.append(qft_b, regs)

    # Phase shifts corresponding to the constant c
    for k in range(n):
        angle = 2 * np.pi * c * (2 ** k) / (2 ** n)
        qc.p(angle, k)

    # Inverse QFT on b register
    inv_qft_b = qft_b.inverse()
    qc.append(inv_qft_b, regs)

    return qc


def add(n: int, a: int, b: int) -> Tuple[int, float]:
    """
    Simulate Draper adder: |a>|b> -> |a>|(a+b) mod 2^n>.
    Returns (most_likely_value_of_b_register, probability).
    """
    qc = QuantumCircuit(2 * n)

    # Encode initial basis state |a>|b>
    for i in range(n):
        if (a >> i) & 1:
            qc.x(i)
        if (b >> i) & 1:
            qc.x(i + n)

    # Append Draper adder circuit
    qc.compose(draper_adder_circuit(n), inplace=True)

    # Simulate
    sv = Statevector.from_label('0' * (2 * n)).evolve(qc)
    probs = sv.probabilities(qargs=range(n, 2 * n))
    idx = int(np.argmax(probs))
    return idx, float(probs[idx])


def add_constant(n: int, b: int, c: int) -> Tuple[int, float]:
    """
    Simulate constant adder: |b> -> |(b+c) mod 2^n>.
    Returns (most_likely_value_of_b_register, probability).
    """
    qc = QuantumCircuit(n)

    # Encode initial basis state |b>
    for i in range(n):
        if (b >> i) & 1:
            qc.x(i)

    # Append constant adder circuit
    qc.compose(constant_adder_circuit(n, c), inplace=True)

    # Simulate
    sv = Statevector.from_label('0' * n).evolve(qc)
    probs = sv.probabilities()
    idx = int(np.argmax(probs))
    return idx, float(probs[idx])
