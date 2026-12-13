Below is `naive.py`, the reference answer in a stress test of the library `{{lib}}`. It must be an independent classical computation of the expected answer: evaluating a hidden function on every input, enumerating all candidates, multiplying explicit matrices and vectors, or a closed-form formula. Any method the specification describes for the brute force is fine.
It is NOT acceptable if it imports qiskit or the library, or if it re-implements the library's own algorithm (for example building the same quantum circuit gate by gate and simulating it), even partially, unless the specification asks for exactly that.

Output JSON only, nothing else: {"brute_force": true} or {"brute_force": false, "reason": "<one short English sentence>"}

# Specification of the library
{{spec}}

# naive.py
{{naive}}
