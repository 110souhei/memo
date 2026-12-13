# VQE (変分量子固有値ソルバー): 2 量子ビットの実ハミルトニアンの最小固有値を、ansatz 回路のエネルギー最小化で求める
import itertools
import math
from typing import List, Sequence, Tuple

import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import SparsePauliOp, Statevector
from scipy.optimize import minimize


def ansatz(theta: Sequence[float]) -> QuantumCircuit:
    """ry(θ0, q0), ry(θ1, q1), cx(q0, q1), ry(θ2, q0), ry(θ3, q1)。
    θ1 = 0 で cos|00> + sin|11> を作り、後ろの ry で両側を回すので、実振幅の 2 量子ビット状態をすべて表せる。"""
    qc = QuantumCircuit(2)
    qc.ry(float(theta[0]), 0)
    qc.ry(float(theta[1]), 1)
    qc.cx(0, 1)
    qc.ry(float(theta[2]), 0)
    qc.ry(float(theta[3]), 1)
    return qc


def _energy(op: SparsePauliOp, theta: Sequence[float]) -> float:
    return float(np.real(Statevector(ansatz(theta)).expectation_value(op)))


def energy(terms: List[Tuple[str, float]], theta: Sequence[float]) -> float:
    """<ψ(θ)|H|ψ(θ)> の実部。terms は (Pauli 文字列, 係数) の列で、文字列の右端の文字が q0 に作用する。"""
    return _energy(SparsePauliOp.from_list(list(terms)), theta)


def vqe(terms: List[Tuple[str, float]]) -> float:
    """BFGS (gtol 1e-12) を 5 つの初期点から回した最小エネルギー。
    初期点は (0.3, 0.3, 0.3, 0.3), (2.1, 0.3, 2.1, 0.3), (0.3, 2.1, 0.3, 2.1), (2.1, 2.1, 2.1, 2.1) と、
    [0, 2π) を 4 等分した 4^4 格子で最良の点。"""
    op = SparsePauliOp.from_list(list(terms))
    f = lambda t: _energy(op, t)
    grid = [2 * math.pi * k / 4 for k in range(4)]
    starts = [(0.3, 0.3, 0.3, 0.3), (2.1, 0.3, 2.1, 0.3), (0.3, 2.1, 0.3, 2.1), (2.1, 2.1, 2.1, 2.1),
              min(itertools.product(grid, repeat=4), key=f)]
    best = math.inf
    for s in starts:
        r = minimize(f, np.array(s, dtype=float), method='BFGS', options={'gtol': 1e-12})
        best = min(best, float(r.fun), f(s))
    return best
