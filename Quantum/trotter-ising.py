# トロッタ分割で横場トポロジカルIsing連鎖の時間発展をシミュレートする
# ただし、クラスやライブラリに依存せず、基本的な量子ゲートのみで実装

from __future__ import annotations

import math
from typing import Iterable

import numpy as np
from qiskit import QuantumCircuit
from qiskit.quantum_info import Statevector


def trotter_circuit(n: int, J: float, h: float, t: float, steps: int) -> QuantumCircuit:
    """
    Build a first‑order Trotter circuit for the transverse‑field Ising chain.

    Parameters
    ----------
    n : int
        Number of qubits (sites) in the chain.
    J : float
        Interaction strength between nearest neighbours.
    h : float
        Transverse field strength.
    t : float
        Total simulation time.
    steps : int
        Number of Trotter steps.

    Returns
    -------
    QuantumCircuit
        The resulting circuit, containing for each step:
        * exp(i J dt Z_i Z_{i+1}) implemented as CX – RZ(−2 J dt) – CX
        * exp(i h dt X_i) implemented as RX(−2 h dt)
    """
    if steps <= 0:
        raise ValueError("steps must be at least 1")
    dt = t / steps
    qc = QuantumCircuit(n)

    for _ in range(steps):
        # interaction terms
        for i in range(n - 1):
            qc.cx(i, i + 1)
            qc.rz(-2 * J * dt, i + 1)
            qc.cx(i, i + 1)
        # transverse field terms
        for i in range(n):
            qc.rx(-2 * h * dt, i)

    return qc


def _global_phase_align(amplitudes: np.ndarray) -> np.ndarray:
    """
    Multiply the state by a global phase so that the first amplitude
    whose magnitude is within 1e‑6 of the maximum magnitude is real
    and positive.
    """
    mags = np.abs(amplitudes)
    max_mag = np.max(mags)
    # find first index within tolerance
    tol = 1e-6
    idx = next(i for i, mag in enumerate(mags) if max_mag - mag <= tol)
    phase = np.angle(amplitudes[idx])
    phase_shift = np.exp(-1j * phase)
    return amplitudes * phase_shift


def trotter_state(n: int, J: float, h: float, t: float, steps: int) -> np.ndarray:
    """
    Return the statevector of the Trotter circuit applied to |0…0⟩,
    after aligning the global phase as specified.

    Parameters
    ----------
    n, J, h, t, steps : same as :func:`trotter_circuit`.

    Returns
    -------
    np.ndarray
        Array of complex amplitudes of shape (2**n,).
    """
    qc = trotter_circuit(n, J, h, t, steps)
    sv = Statevector.from_label("0" * n).evolve(qc)
    amps = sv.data
    return _global_phase_align(amps)


def magnetization(n: int, J: float, h: float, t: float, steps: int) -> float:
    """
    Expectation value of (1/n) Σ_i Z_i in the state produced by
    ``trotter_state``.

    Parameters
    ----------
    n, J, h, t, steps : same as :func:`trotter_circuit`.

    Returns
    -------
    float
        Magnetization.
    """
    amps = trotter_state(n, J, h, t, steps)
    probs = np.abs(amps) ** 2
    dim = 2 ** n
    if n == 0:
        return 0.0
    # Prepare indices to extract bits
    idxs = np.arange(dim)
    magnet = 0.0
    for i in range(n):
        bit = (idxs >> i) & 1
        eigvals = 1 - 2 * bit  # +1 for 0, -1 for 1
        magnet += np.dot(eigvals, probs)
    return magnet / n
