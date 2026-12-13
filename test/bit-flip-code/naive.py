import sys
import math
import numpy as np

# ブラフー・フォースで 5 個のクォビットビットフリップコードを実行する
# 5qubit のベクトル（32 要素）を操作し、状態を更新する

def apply_single(v, q, G):
    """Apply single qubit unitary G (2x2) to qubit q (0-indexed) on vector v."""
    new = np.empty_like(v)
    stride = 1 << q
    for i in range(0, 32, stride * 2):
        for j in range(stride):
            i0 = i + j
            i1 = i0 + stride
            a0 = v[i0]
            a1 = v[i1]
            new[i0] = G[0, 0] * a0 + G[0, 1] * a1
            new[i1] = G[1, 0] * a0 + G[1, 1] * a1
    return new

def apply_cx(v, ctrl, tgt):
    """Apply CNOT with control ctrl and target tgt on vector v."""
    new = np.copy(v)
    for i in range(32):
        if (i >> ctrl) & 1:
            j = i ^ (1 << tgt)
            new[i] = v[j]
    return new

def apply_rx(v, q, theta):
    """Apply RX(theta) on qubit q."""
    c = math.cos(theta / 2)
    s = math.sin(theta / 2)
    G = np.array([[c, -1j * s], [-1j * s, c]], dtype=complex)
    return apply_single(v, q, G)

def apply_correction(v):
    """Apply syndrome‑dependent X corrections."""
    new = np.empty_like(v)
    for i in range(32):
        s3 = (i >> 3) & 1
        s4 = (i >> 4) & 1
        if s3 == 1 and s4 == 0:      # (1,0) → flip q0
            j = i ^ (1 << 0)
        elif s3 == 1 and s4 == 1:    # (1,1) → flip q1
            j = i ^ (1 << 1)
        elif s3 == 0 and s4 == 1:    # (0,1) → flip q2
            j = i ^ (1 << 2)
        else:                         # (0,0) → no flip
            j = i
        new[i] = v[j]
    return new

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    idx = 0
    T = int(data[idx]); idx += 1
    out_lines = []

    for _ in range(T):
        _ = data[idx]; idx += 1                     # operation_id (ignore)
        a_r = float(data[idx]);     a_i = float(data[idx+1])
        b_r = float(data[idx+2]);   b_i = float(data[idx+3])
        error_qubit = int(float(data[idx+4]))   # may be -1
        theta = float(data[idx+5])
        idx += 6

        alpha = a_r + 1j * a_i
        beta  = b_r + 1j * b_i
        psi = np.array([alpha, beta], dtype=complex)

        # initial state: |psi> on q0, |0> on others
        v = np.zeros(32, dtype=complex)
        state0 = np.kron([1,0,0], [1,0])  # placeholder
        # easier: directly set index 0 to alpha, index 1 to beta
        v[0] = alpha
        v[1] = beta

        # Encode
        v = apply_cx(v, 0, 1)
        v = apply_cx(v, 0, 2)

        # Error
        if error_qubit != -1:
            v = apply_rx(v, error_qubit, theta)

        # Syndrome extraction
        v = apply_cx(v, 0, 3)
        v = apply_cx(v, 1, 3)
        v = apply_cx(v, 1, 4)
        v = apply_cx(v, 2, 4)

        # Correction
        v = apply_correction(v)

        # Decode
        v = apply_cx(v, 0, 2)
        v = apply_cx(v, 0, 1)

        # Reduced density matrix on q0
        even = np.arange(0, 32, 2)
        odd  = even + 1
        rho = np.zeros((2, 2), dtype=complex)
        rho[0, 0] = np.sum(np.abs(v[even])**2)
        rho[1, 1] = np.sum(np.abs(v[odd])**2)
        rho[0, 1] = np.sum(v[even] * np.conj(v[odd]))
        rho[1, 0] = np.sum(v[odd] * np.conj(v[even]))

        fidelity = np.real(np.vdot(psi, rho @ psi))
        if abs(fidelity) < 1e-12:
            fidelity = 0.0
        if fidelity > 1.0:
            fidelity = 1.0
        if fidelity < 0.0:
            fidelity = 0.0

        # Syndrome probabilities
        probs = [0.0, 0.0, 0.0, 0.0]
        for i in range(32):
            s = ((i >> 3) & 1) + 2 * ((i >> 4) & 1)
            probs[s] += abs(v[i])**2

        out_lines.append(
            f'{fidelity:.9f} ' +
            ' '.join(f'{p:.9f}' for p in probs)
        )

    sys.stdout.write('\n'.join(out_lines))

if __name__ == '__main__':
    main()
