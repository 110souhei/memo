The stress test of the library `{{lib}}` failed. Files: the library, `gen.cpp` (random inputs), `sol.cpp` (answers by calling the library), `naive.cpp` (independent brute force).

# Failure
{{failure}}

# Your task
Find the bug. The specification and the header comment of gen.cpp (input format and what to print) are the source of truth.
1. For an output mismatch, first work out by hand the correct value of the first differing output line from the input. The program whose output differs from your value is the wrong one.
2. If sol.cpp and naive.cpp compute different things (e.g. different operations), the gen.cpp header decides. If the header is silent or ambiguous, fix gen.cpp so the header states it (and encodes any choice in the input).
3. Otherwise: usually the library, or the way sol.cpp calls it, is wrong. naive.cpp is wrong only when it misreads the input or breaks the specification. gen.cpp is wrong only when it breaks its own header or the constraints.
4. naive.cpp must stay a direct brute force (exhaustive search, simulation, recomputing from scratch). Never put the library's algorithm or another clever method into it to make the outputs agree.
Reply with at most 3 short lines explaining the cause, then a line `FILE: <name>` where <name> is one of {{choices}}, then the complete corrected file in one ```cpp block. Change only that one file. Keep the library's public API, algorithm and complexity: never replace it with a slower method (such as a brute force) that only passes these small tests, because the harness also measures its speed on a worst-case input.
{{hint}}
# Specification
{{spec}}

{{files}}
