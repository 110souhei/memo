# 量子計数: 基本ゲートから Grover と逆 QFT を構成
import numpy as np
from typing import List, Tuple
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector, Operator

def _mcz(qc: QuantumCircuit, n: int) -> None:
    """全量子ビットが 1 のときだけ位相を -1 にする (n = 1 なら z、それ以外は h・mcx・h)。"""
    if n == 1:
        qc.z(0)
    else:
        qc.h(n - 1)
        qc.mcx(list(range(n - 1)), n - 1)
        qc.h(n - 1)


def grover_circuit(n: int, marked: List[int]) -> QuantumCircuit:
    """Grover 演算子 G = (2|s><s| - I) O を基本ゲートで作る (O は marked の基底状態の位相を反転する)。
    拡散部の h・x・mcz・x・h は I - 2|s><s| = -(2|s><s| - I) なので、global_phase に pi を足して大域位相まで合わせる
    (制御付きにすると大域位相が相対位相になるため)。"""
    qc = QuantumCircuit(n)
    for m in marked:
        zeros = [i for i in range(n) if not (m >> i) & 1]
        for i in zeros:
            qc.x(i)
        _mcz(qc, n)
        for i in zeros:
            qc.x(i)
    qc.h(range(n))
    qc.x(range(n))
    _mcz(qc, n)
    qc.x(range(n))
    qc.h(range(n))
    qc.global_phase += np.pi
    return qc

def quantum_counting(n: int, marked: List[int], t: int) -> Tuple[List[float], float]:
    """
    Quantum counting with t counting qubits and n search qubits.
    Returns: (probabilities list for y=0..2^t-1, M_est for the mode y*).
    """
    total_qubits = t + n
    counts_q = list(range(t))
    search_q = list(range(t, t + n))

    # Initial state: |+>^t ⊗ |s> = H^t ⊗ H^n |0>^(t+n)
    qc = QuantumCircuit(total_qubits)
    for q in counts_q:
        qc.h(q)
    for q in search_q:
        qc.h(q)

    # Precompute Grover unitary matrix
    G_mat = Operator(grover_circuit(n, marked)).data

    # Apply controlled G^(2^k)
    for k in range(t):
        power = 1 << k          # 2^k
        G_pow = np.linalg.matrix_power(G_mat, power)
        Gc = QuantumCircuit(n)
        Gc.unitary(G_pow, list(range(n)), label=f"Gpow{power}")
        controlled_gate = Gc.to_gate().control(1)
        qc.append(controlled_gate, [k] + search_q)

    # Inverse QFT on counting qubits
    # h(j); for k<j: cp(pi/2^(j-k), j, k); swap(i, t-1-i)
    for j in range(t - 1, -1, -1):
        qc.h(counts_q[j])
        for k_ in range(j - 1, -1, -1):
            theta = np.pi / (1 << (j - k_))
            qc.cp(theta, counts_q[j], counts_q[k_])
    for i in range(t // 2):
        qc.swap(counts_q[i], counts_q[t - 1 - i])

    # Simulate the state vector and extract probabilities of counting qubits
    state = Statevector.from_label('0' * total_qubits)
    state = state.evolve(qc)
    probs = state.probabilities(qargs=counts_q)

    # Most likely outcome y*
    y_star = int(np.argmax(probs))
    # In case of ties, np.argmax gives first index, which is smallest y
    M_est = (1 << n) * np.sin(np.pi * y_star / (1 << t)) ** 2

    return list(probs), float(M_est)
