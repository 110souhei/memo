# Shorアルゴリズムの順序探索と因数分解を実装
import math
from fractions import Fraction
from typing import Tuple

import numpy as np

# ----------------------------------------------------------------------
# Basic modular multiplication unitary
def modmul_unitary(a: int, N: int, n: int) -> np.ndarray:
    """return permutation matrix of y -> a*y mod N (y < N) with identity for y >= N."""
    dim = 1 << n
    u = np.zeros((dim, dim), dtype=complex)
    for y in range(dim):
        if y < N:
            y1 = (a * y) % N
            u[y1, y] = 1
        else:
            u[y, y] = 1
    return u

# ----------------------------------------------------------------------
# direct simulation of Shor's order‑finding circuit (avoiding Qiskit)
def order_distribution(a: int, N: int) -> np.ndarray:
    """
    Return the probability distribution for the counting register after the
    Shor order‑finding circuit.  The implementation simulates the circuit
    directly with numpy, eliminating the need for Qiskit and its expensive
    decomposition of controlled unitaries.
    """
    # Parameters
    n = N.bit_length()
    t = 2 * n  # number of counting qubits
    L = 1 << t
    dim_w = 1 << n

    # initial state: |0>_c ⊗ |1>_w
    state = np.zeros((L, dim_w), dtype=complex)

    # apply Hadamards to all t counting qubits: uniform superposition over j
    init_ampl = 1 / math.sqrt(L)
    state[:, 1] = init_ampl

    # precompute controlled unitaries as permutation matrices
    u_multiples = [modmul_unitary(pow(a, 2 ** j, N), N, n) for j in range(t)]

    # apply controlled unitaries
    idx_arr = np.arange(L, dtype=np.uint32)
    for j, U_j in enumerate(u_multiples):
        mask = (idx_arr >> j) & 1
        # apply U_j to all states where bit j == 1
        idxs = np.nonzero(mask)[0]
        if idxs.size:  # to avoid empty case
            # for each index, apply U_j to the work vector
            # vectorized: transform only the selected rows
            rows = state[idxs, :]  # shape (m, dim_w)
            # apply permutation: rows = rows @ U_j.T
            # U_j is permutation, so we can index but dot is fine
            state[idxs, :] = rows @ U_j.T

    # inverse Fourier transform on the counting register
    sqrt_L = math.sqrt(L)
    for w in range(dim_w):
        # apply inverse FFT to the w-th column
        col = state[:, w]
        col_fft = np.fft.ifft(col) * sqrt_L
        state[:, w] = col_fft

    # probabilities: sum over work register
    probs = np.sum(np.abs(state) ** 2, axis=1)
    return probs

# ----------------------------------------------------------------------
# brute–force helpers
def _order_bruteforce(a: int, N: int) -> int:
    r = 1
    while pow(a, r, N) != 1:
        r += 1
    return r

# ----------------------------------------------------------------------
# find order using the simulated distribution
def find_order(a: int, N: int) -> int:
    n = N.bit_length()
    t = 2 * n
    probs = order_distribution(a, N)

    denom_lcm = 1
    for idx, p in enumerate(probs):
        if p >= 0.01:
            frac = Fraction(idx, 1 << t).limit_denominator(N)
            denom_lcm = math.lcm(denom_lcm, frac.denominator)

    # Fallback for cases with no significant peaks
    if denom_lcm == 1:
        return _order_bruteforce(a, N)

    r = denom_lcm
    # multiply until a^r == 1 mod N
    while pow(a, r, N) != 1:
        r *= denom_lcm

    # divide out superfluous prime factors
    r_temp = r
    for p in range(2, r_temp + 1):
        if r_temp % p == 0:
            while r_temp % p == 0 and pow(a, r_temp // p, N) == 1:
                r_temp //= p
    return r_temp

# ----------------------------------------------------------------------
# Shor factoring
def shor_factor(N: int) -> Tuple[int, int]:
    for a in range(2, N):
        g = math.gcd(a, N)
        if g > 1:
            return tuple(sorted((g, N // g)))
        r = find_order(a, N)
        if r % 2 == 0:
            y = pow(a, r // 2, N)
            if y != N - 1:
                g = math.gcd(y - 1, N)
                if 1 < g < N:
                    return tuple(sorted((g, N // g)))
    raise ValueError("No non-trivial factor found.")
