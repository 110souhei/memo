# 状態準備に関するモジュール（Mottonen法）
import math
from typing import Any

import numpy as np
from qiskit import QuantumCircuit
from qiskit.circuit.library.standard_gates import RYGate, PhaseGate
from qiskit.quantum_info import Statevector


def prepare_state(amps: np.ndarray) -> QuantumCircuit:
    """
    任意の状態ベクトルを Mottonen 置換で作成する。
    :param amps: 大きさが 2**n の複素ベクトル（正規化済み）。
    :return: 対応する量子回路（初期状態 |0…0> から目的状態への変換）。
    """
    # n qubits
    n = int(math.log2(len(amps)))
    qc = QuantumCircuit(n)

    # ----------------------------------------------------
    # 1. 振幅準備（R_y で各ビットを切り分ける）
    # ----------------------------------------------------
    for l in reversed(range(n)):  # l = most significant … least
        higher_qubits = list(range(l + 1, n))
        num_ctrl = n - 1 - l
        for c in range(1 << num_ctrl):
            idx0 = idx1 = 0.0
            for k in range(len(amps)):
                if ((k >> (l + 1)) & ((1 << num_ctrl) - 1)) != c:
                    continue
                if ((k >> l) & 1) == 0:
                    idx0 += abs(amps[k]) ** 2
                else:
                    idx1 += abs(amps[k]) ** 2
            norm0 = math.sqrt(idx0)
            norm1 = math.sqrt(idx1)
            if norm0 == 0 and norm1 == 0:
                continue  # skip empty block
            theta = 2 * math.atan2(norm1, norm0)
            ry = RYGate(theta)
            if num_ctrl == 0:
                qc.append(ry, [l])
            else:
                ctl_gate = ry.control(num_ctrl, ctrl_state=c)
                qc.append(ctl_gate, higher_qubits + [l])

    # ----------------------------------------------------
    # 2. 位相準備（PhaseGate で |k> に対する位相を付与）
    # ----------------------------------------------------
    if n == 1:
        for k, amp in enumerate(amps):
            if amp == 0:
                continue
            angle = np.angle(amp)
            if k & 1:  # bit 0 is 1
                qc.p(angle, 0)
            else:  # bit 0 is 0 -> X‑P‑X
                qc.x(0)
                qc.p(angle, 0)
                qc.x(0)
    else:
        higher_qubits = list(range(1, n))
        for k, amp in enumerate(amps):
            if amp == 0:
                continue
            angle = np.angle(amp)
            ctrl_state = k >> 1
            ctl_gate = PhaseGate(angle).control(n - 1, ctrl_state=ctrl_state)
            if k & 1:  # bit 0 is 1
                qc.append(ctl_gate, higher_qubits + [0])
            else:  # bit 0 is 0 -> X‑P‑X
                qc.x(0)
                qc.append(ctl_gate, higher_qubits + [0])
                qc.x(0)

    return qc


def prepared_amplitudes(amps: np.ndarray) -> np.ndarray:
    """
    prepare_state(amps) をシミュレートし、最初に大きさが最大の振幅を実正に合わせるための
    1 次元全体の位相を掛けた状態ベクトルを返す。
    """
    n = int(math.log2(len(amps)))
    qc = prepare_state(amps)
    sv = Statevector.from_label('0' * n).evolve(qc)
    vec = sv.data.copy()
    mags = np.abs(vec)
    maxmag = np.max(mags)
    eps = 1e-6
    cand = np.where(np.abs(mags - maxmag) <= eps)[0]
    if len(cand) == 0:  # shouldn't happen for normalized amplitudes
        return vec
    idx = cand[0]
    phase = np.exp(-1j * np.angle(vec[idx]))
    return vec * phase
