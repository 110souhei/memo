import importlib.util, os, sys
LIB = '../../Quantum/trotter-ising.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    it = iter(data)
    t = int(next(it))
    out_lines = []
    for _ in range(t):
        op = int(next(it))
        n = int(next(it))
        J = float(next(it))
        h = float(next(it))
        time = float(next(it))
        steps = int(next(it))

        if op == 0:
            state = lib.trotter_state(n, J, h, time, steps)
            for amp in state:
                out_lines.append(f"{amp.real:.9f} {amp.imag:.9f}")
        else:  # op == 1
            mag = lib.magnetization(n, J, h, time, steps)
            out_lines.append(f"{mag:.9f}")

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
