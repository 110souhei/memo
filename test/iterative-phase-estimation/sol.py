import importlib.util, os, sys

LIB = '../../Quantum/iterative-phase-estimation.py'
_spec = importlib.util.spec_from_file_location(
    'lib',
    os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().strip().split()
    if not data:
        return
    idx = 0
    T = int(data[idx]); idx += 1
    out_lines = []

    for _ in range(T):
        # operation identifier (ignored, but read)
        _op = data[idx]; idx += 1
        t = int(data[idx]); idx += 1
        phi = float(data[idx]); idx += 1

        y, probs = lib.ipe(phi, t)

        out_lines.append(str(y))
        for p in probs:
            out_lines.append(f'{p:.9f}')

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
