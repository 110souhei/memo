import importlib.util, os, sys
LIB = '../../Quantum/draper-adder.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main() -> None:
    data = sys.stdin.read().split()
    it = iter(data)
    T = int(next(it))
    out = []
    for _ in range(T):
        op = int(next(it))
        n  = int(next(it))
        p1 = int(next(it))
        p2 = int(next(it))
        if op == 1:                         # add a b
            a, b = p1, p2
            val, prob = lib.add(n, a, b)
        else:                               # add_constant b c
            b, c = p1, p2
            val, prob = lib.add_constant(n, b, c)
        out.append(f'{val} {prob:.9f}')
    sys.stdout.write('\n'.join(out))

if __name__ == '__main__':
    main()
