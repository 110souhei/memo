Write `{{tdir}}/naive.cpp`, an independent brute force used as the reference answer in a stress test. It reads the input described in gen.cpp and prints exactly the output documented there.

Requirements:
- Print exactly what the `// 答え:` lines of gen.cpp say (the same operation or quantity, the same format). Do not choose an operation yourself.
- Standalone: `#include <bits/stdc++.h>`, `using namespace std;`. Do not include any library file.
- Use the most direct, obviously correct method: exhaustive search, bitmask enumeration, simulation, painting unit cells of a small grid, recomputing everything from scratch after each update, copying the whole state for every version, O(n^3) loops. Inputs are tiny, so speed does not matter; correctness and faithfulness to the specification are all that matter.
- Forbidden: sweep lines, segment trees, Fenwick trees, union-find with tricks, binary search, DP optimizations, or anything resembling the library's algorithm. If the values in the input are too large to enumerate directly, compress coordinates and still enumerate every cell or element. No fallback to a faster method for larger inputs either: every input is tiny.
- Begin with one comment line in Japanese that says what the brute force does.

# Specification
{{spec}}

# gen.cpp
{{gen}}
