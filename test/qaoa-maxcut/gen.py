# 使い方: python gen.py <seed>
# 出力:
#   T  - number of test cases (5 ≤ T ≤ 12)
#   (empty line)
#   n m  - number of qubits and number of edges
#   m lines: each "u v" with 0 ≤ u < v < n
#   gamma beta  - two real numbers in [0, π], each formatted with 12 significant digits
#   k  - grid size, integer 2 ≤ k ≤ 5
#   (empty line)
#   ... repeat for each test case
# 答え:
#   For each case, four lines:
#     expected_cut        (9 decimal places)
#     best_expected_cut   (9 decimal places)
#     best_gamma          (9 decimal places)
#     best_beta           (9 decimal places)


import sys, random, math

def fmt_real(x: float) -> str:
    return f"{x:.12g}"

def main() -> None:
    rng = random.Random(int(sys.argv[1]))
    T = rng.randint(5, 12)

    cases = []

    # Special edge cases
    specials = [
        (2, [], 0),                     # n=2, no edges
        (2, [(0, 1)], 1),               # n=2, full edge
        (3, [], 2),                     # n=3, no edges
        (3, [(0, 1), (0, 2), (1, 2)], 3),  # n=3, complete graph
    ]
    for n, edges, _ in specials:
        gamma = rng.uniform(0, math.pi)
        beta = rng.uniform(0, math.pi)
        k = rng.randint(2, 5)
        cases.append((n, edges, gamma, beta, k))
        if len(cases) >= T:
            break

    # Remaining random cases
    while len(cases) < T:
        n = rng.randint(2, 6)
        all_edges = [(i, j) for i in range(n) for j in range(i+1, n)]
        rng.shuffle(all_edges)
        m = rng.randint(0, len(all_edges))
        edges = all_edges[:m]
        gamma = rng.uniform(0, math.pi)
        beta = rng.uniform(0, math.pi)
        k = rng.randint(2, 5)
        cases.append((n, edges, gamma, beta, k))

    # Output
    out_lines = [str(T)]
    for n, edges, gamma, beta, k in cases:
        out_lines.append("")                 # empty line before each case
        out_lines.append(f"{n} {len(edges)}")
        for u, v in edges:
            out_lines.append(f"{u} {v}")
        out_lines.append(f"{fmt_real(gamma)} {fmt_real(beta)}")
        out_lines.append(str(k))

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
