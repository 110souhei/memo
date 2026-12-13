Write `{{tdir}}/naive.py`, an independent classical brute force used as the reference answer in a stress test. It reads the input described in gen.py and prints exactly the output documented there.

Requirements:
- Print exactly what the `# 答え:` lines of gen.py say (the same quantity, the same format). Do not choose an operation yourself.
- Standalone: only the Python standard library and numpy. Do not import qiskit or load the library under test.
- Compute the expected answer classically by the most direct, obviously correct method: evaluate the hidden function on every input, enumerate every candidate, multiply explicit matrices and vectors, or use the closed-form formula, as the specification describes for the brute force. Inputs are tiny, so speed does not matter; correctness and faithfulness to the specification are all that matter.
- Begin with one comment line in Japanese that says what the brute force does.

# Specification
{{spec}}

# gen.py
{{gen}}
