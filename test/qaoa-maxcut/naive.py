# 直接のクラスカル風ボトムアップで期待カットを計算する
import sys, math, numpy as np

def expected_cut(n, edges, gamma, beta):
    N = 1 << n
    # uniform superposition
    state = np.full(N, 1/ math.sqrt(N), dtype=complex)

    # cost phase
    for idx in range(N):
        sum_z = 0
        for u, v in edges:
            bu = 1 if ((idx >> u) & 1) == 0 else -1
            bv = 1 if ((idx >> v) & 1) == 0 else -1
            sum_z += bu * bv
        phase = np.exp(-1j * gamma * sum_z)
        state[idx] *= phase

    # RX(2beta) on each qubit
    R = np.array([[math.cos(beta), -1j*math.sin(beta)],
                  [-1j*math.sin(beta), math.cos(beta)]], dtype=complex)
    Rkron = np.eye(1, dtype=complex)
    for _ in range(n):
        Rkron = np.kron(Rkron, R)

    state = Rkron @ state

    probs = np.abs(state)**2
    cut = 0.0
    for idx in range(N):
        w = probs[idx]
        cut_size = 0
        for u, v in edges:
            bu = (idx >> u) & 1
            bv = (idx >> v) & 1
            if bu != bv:
                cut_size += 1
        cut += w * cut_size
    return cut

def best_grid(n, edges, k):
    best_val = -1.0
    best_g = 0.0
    best_b = 0.0
    for i in range(k):
        gamma = math.pi * i / k
        for j in range(k):
            beta = math.pi * j / (2*k)
            val = expected_cut(n, edges, gamma, beta)
            if val > best_val + 1e-9:
                best_val = val
                best_g = gamma
                best_b = beta
    return best_val, best_g, best_b

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        # skip possible blank line: already split removed empties
        n = int(next(it))
        m = int(next(it))
        edges = []
        for __ in range(m):
            u = int(next(it)); v = int(next(it))
            edges.append((u, v))
        gamma = float(next(it)); beta = float(next(it))
        k = int(next(it))
        expcut = expected_cut(n, edges, gamma, beta)
        best_val, best_g, best_b = best_grid(n, edges, k)
        out_lines.append(f"{expcut:.9f}")
        out_lines.append(f"{best_val:.9f}")
        out_lines.append(f"{best_g:.9f}")
        out_lines.append(f"{best_b:.9f}")
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
