Below is `naive.cpp`, the reference answer in a stress test of the library `{{lib}}`. It must be an independent brute force: a direct, obviously correct method for tiny inputs, such as exhaustive enumeration, simulation, recomputing everything from scratch, painting unit cells, or plain nested loops. A simple sieve, sorting, or a BFS/DFS on a tiny graph is fine, and so is any method the specification describes for the brute force.
It is NOT a brute force if it implements the library's own algorithm, or another clever algorithm or data structure for the same task (for example the Hungarian method, a segment tree or Fenwick tree, a sweep line, a sparse table, or a DP optimization), even partially.

Output JSON only, nothing else: {"brute_force": true} or {"brute_force": false, "reason": "<one short English sentence>"}

# Specification of the library
{{spec}}

# naive.cpp
{{naive}}
