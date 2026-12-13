# Quantum Fourier Transform（QFT）を h, cp, swap を使って構築するモジュール
import math
from typing import List

import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def _build_qft_forward(n: int) -> QuantumCircuit:
    """qft の前向き回路（正しい位相角を持つ）を構築する。"""
    qc = QuantumCircuit(n)
    for j in reversed(range(n)):
        qc.h(j)
        for k in range(j):
            angle = np.pi / 2 ** (j - k)
            qc.cp(angle, k, j)
    for i in range(n // 2):
        qc.swap(i, n - 1 - i)
    return qc


def qft_circuit(n: int, inverse: bool = False) -> QuantumCircuit:
    """
    n qubit 用の QFT 電路を返す。
    inverse=True の場合は逆 QFT（逆位相と逆順）を返す。
    """
    if inverse:
        # 正向き QFT の逆を取り、正しく逆位相と逆順になる
        qc = _build_qft_forward(n)
        return qc.inverse()
    else:
        return _build_qft_forward(n)


def apply_qft(amps: List[complex], inverse: bool = False) -> List[complex]:
    """
    与えられた振幅リスト amps を QFT で変換して、結果の振幅リストを返す。

    Parameters
    ----------
    amps : list[complex]
        2^n 本ノットの振幅リスト。正規化されていると仮定する。
    inverse : bool, optional
        逆 QFT を適用するかどうか (default: False)。

    Returns
    -------
    list[complex]
        QFT/逆 QFT で得られた振幅リスト。長さは元と同じ。``float`` の誤差は 0。
    """
    n = int(math.log2(len(amps)))
    if 2 ** n != len(amps):
        raise ValueError("amplitudes length must be a power of 2")
    sv = Statevector(amps)
    qc = qft_circuit(n, inverse=inverse)
    sv = sv.evolve(qc)
    return sv.data.tolist()
