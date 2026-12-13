import importlib.util, os, sys
LIB = '../../Quantum/shor.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    if not data:
        return
    it = iter(data)
    try:
        T = int(next(it))
    except StopIteration:
        return
    out_lines = []
    for _ in range(T):
        try:
            op = int(next(it))
        except StopIteration:
            break
        if op == 1:
            N = int(next(it)); a = int(next(it))
            try:
                r = lib.find_order(a, N)
                out_lines.append(str(r))
            except Exception:
                out_lines.append("BAD")
        elif op == 2:
            N = int(next(it))
            try:
                p1, p2 = lib.shor_factor(N)
                out_lines.append(f"{p1} {p2}")
            except Exception:
                out_lines.append("BAD")
        else:
            out_lines.append("BAD")
    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
