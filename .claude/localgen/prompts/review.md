The library below passed its stress tests against a brute force on small inputs. Small tests cannot show whether it follows the specification, so check only that:
1. If the specification names an algorithm or data structure, the library uses it (not a different method).
2. Every operation meets the time complexity the specification requires or implies (including the speed target). A brute force, or a method that is slower in the worst case, does not.
3. The library provides the whole API in the specification: names, arguments, callbacks and options.
Do not report style, naming or missing comments, and do not guess at bugs in the outputs.

Output JSON only, nothing else: {"ok": true} or {"ok": false, "problems": ["<one short English sentence per problem>"]}

# Specification
{{spec}}

# The library: {{lib}}
{{library}}
