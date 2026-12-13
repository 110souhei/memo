import importlib.util, os, sys
LIB = '../../Quantum/superdense-coding.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    T = int(data[0])
    idx = 1
    out_lines = []
    for _ in range(T):
        m0 = int(data[idx]); m1 = int(data[idx+1]); theta = float(data[idx+2])
        idx += 3
        probs = lib.superdense(m0, m1, theta)
        for p in probs:
            out_lines.append(f'{p:.9f}')
    sys.stdout.write('\n'.join(out_lines))

if __name__ == '__main__':
    main()
