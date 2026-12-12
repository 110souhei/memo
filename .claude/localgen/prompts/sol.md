Write `{{tdir}}/sol.cpp`. It reads the input described in gen.cpp, solves every case by calling the library `{{lib}}`, and prints exactly the output documented in gen.cpp.

Requirements:
- The file starts with exactly these lines:
```cpp
{{sol_head}}
```
- Print exactly what the `// 答え:` lines of gen.cpp say (the same operation or quantity, the same format). Do not choose an operation yourself.
- Treat every input the same way: never detect the big speed-test case or skip work for it.
- Never copy or reimplement the library: call its API.
- When the library may return any one of several valid answers, check the answer in sol.cpp (e.g. every matched pair is a real edge, the order is topological) and print a line starting with `BAD` if it is invalid; otherwise print the canonical value documented in gen.cpp.

# gen.cpp
{{gen}}

# The library: {{lib}}
{{library}}
{{ref}}
