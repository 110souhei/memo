Write `{{tdir}}/sol.py`. It reads the input described in gen.py, solves every case by calling the library `{{lib}}`, and prints exactly the output documented in gen.py.

Requirements:
- The file starts with exactly these lines. They load the library module as `lib`; call its API as `lib.<name>(...)`:
```python
{{sol_head}}
```
- Print exactly what the `# 答え:` lines of gen.py say (the same quantity, the same format). Do not choose an operation yourself.
- Treat every input the same way.
- Never copy or reimplement the library: call its API. Use numpy only to build the arguments and to format the results.
- For every circuit-building function in the specification (`..._circuit`, oracle, diffuser, ansatz, ...), call it once with the case's parameters and print a line starting with `BAD` if the result is not a `qiskit.QuantumCircuit`.
- When the library may return any one of several valid answers, check the answer in sol.py and print a line starting with `BAD` if it is invalid; otherwise print the canonical value documented in gen.py.

# gen.py
{{gen}}

# The library: {{lib}}
{{library}}
{{ref}}
