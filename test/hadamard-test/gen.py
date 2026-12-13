# 使い方: python gen.py <seed>
# 出力: <the input this program prints, line by line, with the meaning of every value>
# 答え: <exactly what sol.py and naive.py must print for each case, line by line, with the number format (e.g. 9 decimals)>
import sys, random
import numpy as np

rng = random.Random(int(sys.argv[1]))

def rand_complex():
    return (rng.random()*2-1) + 1j*(rng.random()*2-1)

def random_unitary(dim):
    a = np.empty((dim, dim), dtype=complex)
    for i in range(dim):
        for j in range(dim):
            a[i, j] = rand_complex()
    q, r = np.linalg.qr(a)
    # Ensure column phases are set so that Q is truly unitary
    diag = np.diag(r)
    phase = np.exp(-1j * np.angle(diag))
    q = q * phase
    return q

def random_psi(dim, real_only=False):
    vec = np.empty(dim, dtype=complex)
    for i in range(dim):
        real = rng.random()*2-1
        imag = 0.0 if real_only else rng.random()*2-1
        vec[i] = complex(real, imag)
    norm = np.linalg.norm(vec)
    if norm == 0:
        vec[0] = 1
        norm = 1
    return vec / norm

def eigenvector(U):
    w, v = np.linalg.eig(U)
    idx = rng.randint(0, len(w)-1)
    vec = v[:, idx]
    norm = np.linalg.norm(vec)
    if norm == 0:
        vec[0] = 1
        norm = 1
    return vec / norm

def basis_vector(dim, index):
    vec = np.zeros(dim, dtype=complex)
    vec[index] = 1.0
    return vec

cases = []

# 0: random unitary, random psi
m0 = rng.randint(1, 3)
dim0 = 1 << m0
U0 = random_unitary(dim0)
psi0 = random_psi(dim0)
cases.append({'m': m0, 'U': U0, 'psi': psi0})

# 1: identity unitary, random psi
m1 = 1
dim1 = 1 << m1
U1 = np.eye(dim1, dtype=complex)
psi1 = random_psi(dim1)
cases.append({'m': m1, 'U': U1, 'psi': psi1})

# 2: random unitary, psi = eigenvector
m2 = 2
dim2 = 1 << m2
U2 = random_unitary(dim2)
psi2 = eigenvector(U2)
cases.append({'m': m2, 'U': U2, 'psi': psi2})

# 3: random unitary, psi real only
m3 = 3
dim3 = 1 << m3
U3 = random_unitary(dim3)
psi3 = random_psi(dim3, real_only=True)
cases.append({'m': m3, 'U': U3, 'psi': psi3})

# 4: basis |0> for m=1
m4 = 1
dim4 = 1 << m4
U4 = random_unitary(dim4)
psi4 = basis_vector(dim4, 0)
cases.append({'m': m4, 'U': U4, 'psi': psi4})

# 5: basis |01> for m=2 (index 1)
m5 = 2
dim5 = 1 << m5
U5 = random_unitary(dim5)
psi5 = basis_vector(dim5, 1)
cases.append({'m': m5, 'U': U5, 'psi': psi5})

# 6: random unitary, random psi
m6 = 3
dim6 = 1 << m6
U6 = random_unitary(dim6)
psi6 = random_psi(dim6)
cases.append({'m': m6, 'U': U6, 'psi': psi6})

# 7: random unitary, psi random real only (for variety)
m7 = 2
dim7 = 1 << m7
U7 = random_unitary(dim7)
psi7 = random_psi(dim7, real_only=True)
cases.append({'m': m7, 'U': U7, 'psi': psi7})

T = len(cases)
print(T)
for case in cases:
    print()  # empty line before each case
    m = case['m']
    dim = 1 << m
    print(m)
    for i in range(dim):
        row = []
        for j in range(dim):
            val = case['U'][i, j]
            row.append(f'{val.real:.12g}')
            row.append(f'{val.imag:.12g}')
        print(' '.join(row))
    psi = case['psi']
    psi_line = []
    for x in psi:
        psi_line.append(f'{x.real:.12g}')
        psi_line.append(f'{x.imag:.12g}')
    print(' '.join(psi_line))
