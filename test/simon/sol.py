import importlib.util, os, sys, numpy as np

LIB = '../../Quantum/simon.py'
_spec = importlib.util.spec_from_file_location(
    'lib',
    os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def expected_s(n, f):
    """Compute the hidden string s from f (n<=4)."""
    size = 1 << n
    # Look for two x with same f value
    for i in range(size):
        for j in range(i + 1, size):
            if f[i] == f[j]:
                return i ^ j
    return 0  # injective

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    t = int(data[0])
    idx = 1
    out_lines = []
    for _ in range(t):
        n = int(data[idx]); idx += 1
        size = 1 << n
        f_vals = [int(data[idx + i]) for i in range(size)]
        idx += size
        f_np = np.array(f_vals, dtype=int)
        ans = lib.simon(n, f_np.tolist())
        correct = expected_s(n, f_vals)
        if ans != correct:
            # Unexpected answer – still output the library result
            out_lines.append(f'BAD {ans} {correct}')
        else:
            out_lines.append(str(ans))
    print('\n'.join(out_lines))

if __name__ == "__main__":
    main()
