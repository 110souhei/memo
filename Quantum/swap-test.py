# このモジュールはスワップテスト回路と計算関数を提供します。
import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector

__all__ = ["swap_test_circuit", "swap_test"]


def swap_test_circuit(m: int) -> QuantumCircuit:
    """
    スワップテスト回路を構築する。
    2m + 1 qubits を使用し、qubit 0 が ancilla になる。
    """
    qc = QuantumCircuit(2 * m + 1)
    qc.h(0)
    for i in range(m):
        qc.cswap(0, 1 + i, 1 + m + i)
    qc.h(0)
    return qc


def swap_test(psi: np.ndarray, phi: np.ndarray) -> tuple[float, float]:
    """
    ある 2^m 次元の状態ベクトル ψ, φ に対してスワップテストを実行し、
    ancilla が 0 になる確率 p0 と |<ψ|φ>|^2 = 2 p0 - 1 を返す。
    """
    # 量子ビット数 (m) を取得
    m = int(np.log2(len(psi)))
    # ancilla を最低位ビットとして初期状態を作る
    anc = np.array([1, 0], dtype=complex)
    init_state = np.kron(phi, np.kron(psi, anc))
    sv = Statevector(init_state)
    # 回路を適用
    qc = swap_test_circuit(m)
    final_sv = sv.evolve(qc)
    # ancilla が 0 の確率
    probs = final_sv.probabilities(qargs=[0])
    p0 = float(probs[0])
    return p0, 2 * p0 - 1
