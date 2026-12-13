import importlib.util, os, sys
LIB = '../../Quantum/qaoa-maxcut.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out_lines = []
    for _ in range(T):
        n = int(next(it))
        m = int(next(it))
        edges = [(int(next(it)), int(next(it))) for _ in range(m)]
        gamma = float(next(it))
        beta = float(next(it))
        k = int(next(it))

        expected = lib.expected_cut(n, edges, gamma, beta)
        best_val, best_gamma, best_beta = lib.qaoa_grid(n, edges, k)

        out_lines.append(f"{expected:.9f}")
        out_lines.append(f"{best_val:.9f}")
        out_lines.append(f"{best_gamma:.9f}")
        out_lines.append(f"{best_beta:.9f}")

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
