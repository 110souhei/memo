import importlib.util, os, sys
LIB = '../../Quantum/quantum-counting.py'
_spec = importlib.util.spec_from_file_location('lib',
    os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    idx = 0
    T = int(data[idx]); idx += 1
    out_lines = []
    for _ in range(T):
        n = int(data[idx]); t = int(data[idx+1]); idx += 2
        k = int(data[idx]); idx += 1
        marks = [int(data[idx + i]) for i in range(k)]
        idx += k
        probs, M_est = lib.quantum_counting(n, marks, t)
        probs_str = " ".join(f"{p:.9f}" for p in probs)
        M_est_str = f"{M_est:.6f}"
        out_lines.append(probs_str)
        out_lines.append(M_est_str)
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
