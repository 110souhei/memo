import importlib.util, os, sys
LIB = '../../Quantum/qft.py'
_spec = importlib.util.spec_from_file_location('lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/')))
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

data = sys.stdin.read().split()
idx = 0
T = int(data[idx]); idx += 1

out_lines = []
for _ in range(T):
    # operation id (0 forward, 1 inverse)
    op = int(data[idx]); idx += 1
    # qubit count
    n = int(data[idx]); idx += 1
    vec_len = 1 << n
    vec = []
    for _i in range(vec_len):
        re = float(data[idx]); im = float(data[idx+1]); idx += 2
        vec.append(complex(re, im))
    result = lib.apply_qft(vec, inverse=(op == 1))
    parts = []
    for comp in result:
        # avoid -0.000000000
        r = 0.0 if abs(comp.real) < 0.5e-9 else comp.real
        i = 0.0 if abs(comp.imag) < 0.5e-9 else comp.imag
        parts.append(f'{r:.9f}')
        parts.append(f'{i:.9f}')
    out_lines.append(' '.join(parts))

print('\n'.join(out_lines))
