# 使い方: python gen.py <seed>
# 出力: <ターボ生成された入力の内容、1 行ずつ、各値の意味をコメントで書く>
# 答え: <sol.py と naive.py が各ケースについて返す出力を 1 行ずつ書き、必要に応じて 9 桁の小数を使う>

import random, sys, math

rng = random.Random(int(sys.argv[1]))

# Pauli strings that may appear in VQE
PAULIS = [
    "II", "IZ", "ZI", "ZZ",
    "XX", "YY", "IX", "XI",
    "XZ", "ZX"
]

def fmt(x):
    """12 significant digits."""
    return f"{x:.12g}"

def rand_theta():
    return [rng.random() * 2 * math.pi for _ in range(4)]

def rand_terms(n):
    terms = []
    for _ in range(n):
        p = rng.choice(PAULIS)
        c = round(rng.uniform(-2, 2), 2)
        terms.append((p, c))
    return terms

cases = []

# 1: Zero Hamiltonian (all terms with zero coefficient)
cases.append((
    [(p, 0.0) for p in PAULIS[:1]],  # only "II" with 0
    rand_theta()
))

# 2: Identity Hamiltonian
cases.append((
    [("II", 1.0)],
    rand_theta()
))

# 3: One ZZ term with coefficient 1
cases.append((
    [("ZZ", 1.0)],
    rand_theta()
))

# 4: One ZZ term with coefficient -1
cases.append((
    [("ZZ", -1.0)],
    rand_theta()
))

# 5: All Pauli strings with zero coefficient except a few random
terms = []
for i, p in enumerate(PAULIS):
    coeff = 0.0 if i % 2 else round(rng.uniform(-2, 2), 2)
    terms.append((p, coeff))
cases.append((terms, rand_theta()))

# 6: All Pauli strings with identical positive coefficient 0.5
cases.append((
    [(p, 0.5) for p in PAULIS],
    rand_theta()
))

# 7: Two opposite-sign terms (XX and YY)
cases.append((
    [("XX", 0.7), ("YY", -0.7)],
    rand_theta()
))

# 8: Random sparse Hamiltonian (1 to 6 random terms)
cases.append((rand_terms(rng.randint(1, 6)), rand_theta()))

print(len(cases))
for terms, theta in cases:
    print()
    print(len(terms))
    for p, c in terms:
        print(p, fmt(c))
    print(' '.join(fmt(t) for t in theta))
