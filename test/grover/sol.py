import importlib.util, os, sys, numpy as np

LIB = '../../Quantum/grover.py'
_spec = importlib.util.spec_from_file_location(
    'lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

def main():
    data = sys.stdin.read().split()
    i = 0
    T = int(data[i]); i += 1
    out_lines = []

    for _ in range(T):
        op = data[i]; i += 1

        if op == "oracle":
            n = int(data[i]); i += 1
            m = int(data[i]); i += 1
            marked = [int(data[j]) for j in range(i, i + m)]
            i += m
            lib.grover_oracle(n, marked)
            out_lines.append(str(n + 1))

        elif op == "diffuser":
            n = int(data[i]); i += 1
            lib.diffuser(n)
            out_lines.append(str(n))

        elif op == "iterations":
            n = int(data[i]); i += 1
            m = int(data[i]); i += 1
            k = lib.grover_iterations(n, m)
            out_lines.append(str(k))

        elif op == "circuit":
            n = int(data[i]); i += 1
            m = int(data[i]); i += 1
            k_val = int(data[i]); i += 1
            marked = [int(data[j]) for j in range(i, i + m)]
            i += m
            lib.grover_circuit(n, marked, k_val)
            out_lines.append(str(n + 1))

        elif op == "search":
            n = int(data[i]); i += 1
            m = int(data[i]); i += 1
            k_raw = int(data[i]); i += 1
            marked = [int(data[j]) for j in range(i, i + m)]
            i += m
            k_pass = None if k_raw == -1 else k_raw
            k, prob = lib.grover_search(n, marked, k_pass)
            out_lines.append(f"{k} {prob:.12f}")

        else:
            raise ValueError(f"Unknown operation: {op}")

    sys.stdout.write("\n".join(out_lines))

if __name__ == "__main__":
    main()
