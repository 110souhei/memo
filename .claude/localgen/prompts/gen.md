Write `{{tdir}}/gen.cpp`, a random input generator for stress-testing the library `{{lib}}` against a brute force.

Requirements:
- A standalone program: `#include <bits/stdc++.h>`, `using namespace std;`, `int main(int argc, char** argv)`, seeded with `mt19937_64 rng(atoll(argv[1]));`, printing to stdout.
- Print T test cases (T between 20 and 50): the first line is T, then the cases. Print one empty line before every case (cin skips it; the harness uses it to cut out a single failing case). These must be the only empty lines: never print an empty line inside a case (for an empty array print nothing, since cin skips whitespace anyway). Keep every case SMALL so the brute force is instant and a failing case is easy to read: sizes about 1..8 and mostly small values (e.g. 0..10, so that ties, equal values and touching boundaries actually happen).
- Mix in edge cases that matter for this library: minimum sizes (n = 1, empty operations when allowed), duplicate or equal values, special shapes (path, star, complete graph, self-loops, multi-edges) and so on. Use extreme values (near 1e9 or 1e18) only in a few cases, and only if the specification allows them.
- Exercise every public function, callback and optional parameter in the specification (for a callback, have sol.cpp and naive.cpp print the values maintained through it). For dynamic structures, interleave updates and queries.
- If the input contains several kinds of data (e.g. which operation to use), encode them in the input so that sol.cpp and naive.cpp can read them; never rely on anything outside the input.
- Refer to earlier versions or objects by their creation index (0, 1, 2, ... in the order they were made), never by ids whose values depend on the implementation (node numbers, pointers, internal root ids). Do not reimplement the library in gen.cpp: it only prints random valid input.
- Before answering, check line by line that the code prints exactly the documented format, including the size line of every case (e.g. `n q`) and exactly as many items or operations as that line says (never skip one after printing the count).
{{perf_rule}}- The file must begin with this header comment, filled in precisely. sol.cpp and naive.cpp are written later from this header alone, so it is the contract between them:
```
// 使い方: gen <seed>{{big_usage}}
// 出力: <the input this program prints, line by line, with the meaning of every value>
// 答え: <exactly what sol.cpp and naive.cpp must print for each case or query, line by line, including which operation or quantity is computed>
```
  If several operations must be tested, put the choice into the input (e.g. an operation id at the start of each case) and describe each one under 答え. The answer must be uniquely determined by the input: when the library may return any one of several valid answers, ask for a canonical value instead (a size, a minimum cost, YES/NO, the smallest vertex of a component rather than its root id, ...) and state that sol.cpp checks validity itself.

# Specification
{{spec}}

# The library under test: {{lib}}
{{library}}
{{ref}}
