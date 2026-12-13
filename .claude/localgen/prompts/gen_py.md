Write `{{tdir}}/gen.py`, a random input generator for stress-testing the library `{{lib}}` against a classical brute force.

Requirements:
- A standalone program: `import random, sys`, `rng = random.Random(int(sys.argv[1]))`, printing to stdout. Do not import qiskit or the library (numpy is allowed, seeded from the same seed, if you need random matrices).
- Print T test cases (T between 5 and 12): the first line is T, then the cases. Print one empty line before every case (the harness uses it to cut out a single failing case). These must be the only empty lines: never print an empty line inside a case. Keep every case SMALL (as few qubits as the specification allows) so the simulation and the brute force are fast and a failing case is easy to read.
- Mix in edge cases that matter for this library: the smallest sizes and special values (zero, all ones, a single marked item, equal or orthogonal states, ...).
- Exercise every public function and optional parameter in the specification. If several operations are tested, put the choice into the input (an operation id at the start of each case); never rely on anything outside the input.
- Print real numbers with 12 significant digits; print a complex number as two real numbers (real part, imaginary part).
- Before answering, check that the code prints exactly the documented format, including the size line of every case and exactly as many items as that line says.
{{perf_rule}}- The file must begin with this header comment, filled in precisely. sol.py and naive.py are written later from this header alone, so it is the contract between them:
```
# 使い方: python gen.py <seed>{{big_usage}}
# 出力: <the input this program prints, line by line, with the meaning of every value>
# 答え: <exactly what sol.py and naive.py must print for each case, line by line, with the number format (e.g. 9 decimals)>
```
  The answer must be uniquely determined by the input: when several answers are valid, ask for a canonical value instead.

# Specification
{{spec}}

# The library under test: {{lib}}
{{library}}
{{ref}}
