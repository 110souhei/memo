# 反復位相推定 (Kitaev): 補助量子ビット 1 個で位相を下位ビットから 1 ビットずつ求める
import math
from typing import Tuple, List

from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def ipe_round_circuit(phi: float, t: int, r: int, omega: float) -> QuantumCircuit:
    """
    1 ラウンド分の量子回路を生成する。

    - ancilla（q0）に |+> を与え、CP(2πφ·2^(t-1-r)) を作用させる。
    - 以前のビットの情報を ω で補正し、p(-2πω) を適用。
    - 最後に H で測定準備を行う。
    """
    qc = QuantumCircuit(2)
    # target qubit (q1) を |1> に準備
    qc.x(1)
    # ancilla の |+> で開始
    qc.h(0)
    # CP(phase) を適用
    cp_angle = 2 * math.pi * phi * (2 ** (t - 1 - r))
    qc.cp(cp_angle, 0, 1)
    # 既存のビット情報で補正
    p_angle = -2 * math.pi * omega
    qc.p(p_angle, 0)
    # 測定準備
    qc.h(0)
    return qc


def ipe(phi: float, t: int) -> Tuple[int, List[float]]:
    """
    イテレーティブ フェーズ 推定を実行する。

    Parameters
    ----------
    phi : float
        0 ≦ phi < 1 で、φ = k / 2^t の場合は確定的に推定できる。
    t : int
        推定精度。t ラウンドで 2^−t まで位相を表す整数 y を得る。

    Returns
    -------
    Tuple[int, List[float]]
        推定される整数 y（φ ≈ y / 2^t）と、各ラウンドで選択した
        出力確率（最も可能性の高いビットを決定した時の確率）を返す。
    """
    y = 0
    probs: List[float] = []

    for r in range(t):
        # 前のビット（LSB から r-1 まで）のみを残した y の余りを取る
        omega = (y % (1 << r)) / (1 << (r + 1))
        qc = ipe_round_circuit(phi, t, r, omega)

        # 初期状態は |0>⊗|0>（ancilla=0, target=0）
        state = Statevector.from_label("00").evolve(qc)

        # ancilla の 0/1 の確率
        p0, p1 = state.probabilities([0])
        # ビット判定 (P1 が P0 より 1e-12 大きければ 1、そうでなければ 0)
        bit = 1 if p1 > p0 + 1e-12 else 0
        y += bit << r

        probs.append(p1 if bit else p0)

    return y, probs
