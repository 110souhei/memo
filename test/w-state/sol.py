import importlib.util, os, sys
import numpy as np

LIB = '../../Quantum/w-state.py'
_spec = importlib.util.spec_from_file_location(
    'lib', os.path.join(os.path.dirname(os.path.abspath(__file__)), *LIB.split('/'))
)
lib = importlib.util.module_from_spec(_spec)
_spec.loader.exec_module(lib)

# Read all tokens (blank lines are ignored)
data = sys.stdin.read().split()
idx = 0
T = int(data[idx]); idx += 1

for ti in range(T):
    n = int(data[idx]); idx += 1

    # Get statevectors from library
    w_vec = lib.w_state(n)
    ghz_vec = lib.ghz_state(n)

    # Output W_n amplitudes
    for i, amp in enumerate(w_vec):
        prob = abs(amp)**2
        if prob > 1e-12:
            print(f"{i} {amp.real:.9f} {amp.imag:.9f}")
    print()  # empty line between W and GHZ

    # Output GHZ_n amplitudes
    for i, amp in enumerate(ghz_vec):
        prob = abs(amp)**2
        if prob > 1e-12:
            print(f"{i} {amp.real:.9f} {amp.imag:.9f}")

    # Empty line between test cases, except after the last one
    if ti != T - 1:
        print()
