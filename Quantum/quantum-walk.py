# 離散時間のコイン付き量子ウォーク (周期 2^n の円環上、アダマールコインと mcx による増減)
# サイクル上の離散時コイン付き量子歩行を構築するライブラリ
# -*- coding: utf-8 -*-

from __future__ import annotations

from typing import Tuple

import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


__all__ = ["walk_circuit", "walk_distribution"]


def _increment(qc: QuantumCircuit, n: int) -> None:
    """クォインのホコイン 1 で位置を +1 する
    位置ビットは q1..qn（最下位ビットは q1）で、n 個ある。
    作用：k = n−1 … 0 に対して  coin とすべて下位ビットコントロールで
    位置ビット k を X する。
    """
    for k in range(n - 1, -1, -1):
        controls = [0] + list(range(1, k + 1))
        qc.mcx(controls, k + 1)


def _decrement(qc: QuantumCircuit, n: int) -> None:
    """条件付きで位置を −1 する。逆演算として
    x(coin); inverse increment; x(coin)
    逆演算は mcx を **逆順**で実行する。
    """
    qc.x(0)
    # inverse order: k = 0 … n-1
    for k in range(n):
        controls = [0] + list(range(1, k + 1))
        qc.mcx(controls, k + 1)
    qc.x(0)


def walk_circuit(n: int, steps: int) -> QuantumCircuit:
    """
    N = 2**n 位置を持つサイクルの離散時コイン付き量子歩行の回路を生成する。

    Parameters
    ----------
    n : int
        位置ベクトルのビット数 (N = 2**n)
    steps : int
        歩行のステップ数

    Returns
    -------
    QuantumCircuit
        量子歩行の回路
    """
    if n < 1:
        raise ValueError("n must be >= 1")
    if steps < 0:
        raise ValueError("steps must be >= 0")

    qc = QuantumCircuit(n + 1)  # q0: coin, q1..qn: position

    for _ in range(steps):
        qc.h(0)            # coin を Hadamard で準備
        _increment(qc, n)  # 位置を +1 する
        _decrement(qc, n)  # 位置を −1 する

    return qc


def walk_distribution(
    n: int, steps: int, coin0: Tuple[complex, complex]
) -> np.ndarray:
    """
    指定ステップ後の位置確率分布を計算する。

    Parameters
    ----------
    n : int
        位置ベクトルのビット数
    steps : int
        歩行のステップ数
    coin0 : tuple[complex, complex]
        初期コイン状態 (|0>, |1>)。正規化済みであることが想定される。

    Returns
    -------
    np.ndarray
        大きさ 2**n の配列で、index k の要素が位置 k の確率。
    """
    if n < 1:
        raise ValueError("n must be >= 1")
    if steps < 0:
        raise ValueError("steps must be >= 0")

    N = 2**n
    # 初期状態 |pos=0> ⊗ |coin0>
    pos_vec = np.zeros(N, dtype=complex)
    pos_vec[0] = 1.0
    coin_vec = np.array(coin0, dtype=complex)
    # 必要なら正規化
    norm = np.linalg.norm(coin_vec)
    if norm == 0:
        raise ValueError("coin0 must not be the zero vector")
    coin_vec = coin_vec / norm
    init_state = np.kron(pos_vec, coin_vec)

    qc = walk_circuit(n, steps)
    final_state = Statevector(init_state).evolve(qc)

    # 位置ビットのみの周辺確率を取得
    probs = final_state.probabilities(qargs=range(1, n + 1))
    return np.array(probs, dtype=complex)
