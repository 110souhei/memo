# 超密度符号化 (superdense coding): 1 量子ビットで 2 ビットを送る回路と、各基底状態の確率
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector
from typing import List


def superdense_circuit(m0: int, m1: int, theta: float = 0.0) -> QuantumCircuit:
    """
    2量子ビット上のスーパーダンスコーディング回路を生成する。
    
    1. Bell対を作成 (h(0)→cx(0,1))
    2. エンコーディング: q0 に
       - z(0) を m0==1 のとき実行
       - x(0) を m1==1 のとき実行
    3. チャネルノイズ: rx(theta) を q0 に適用
    4. デコーディング: cx(0,1)→h(0)
    
    ノイズがゼロの場合、戻り状態は |m1 m0>（q0=最下位ビット）になる。
    """
    qc = QuantumCircuit(2, name="superdense_circuit")
    # Bell pair
    qc.h(0)
    qc.cx(0, 1)

    # Encoding
    if m0:
        qc.z(0)
    if m1:
        qc.x(0)

    # Channel noise
    qc.rx(theta, 0)

    # Decoding
    qc.cx(0, 1)
    qc.h(0)
    return qc


def superdense(m0: int, m1: int, theta: float = 0.0) -> List[float]:
    """
    superdense_circuit を実行し、4つの基底状態（q0 + 2*q1）に対する正確確率配列を
    返す。リストは [P(|00>), P(|01>), P(|10>), P(|11>)] の順である。
    """
    qc = superdense_circuit(m0, m1, theta)
    # 初期状態 |00>
    sv = Statevector.from_label("00")
    # 回路適用
    ev = sv.evolve(qc)
    # 正確確率ベクトル
    return ev.probabilities().tolist()
