// Strassen algorithm for matrix multiplication modulo mod

vector<vector<ll>> add(const vector<vector<ll>>& X, const vector<vector<ll>>& Y) {
    int n = X.size(), m = X[0].size();
    vector<vector<ll>> Z(n, vector<ll>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ll v = X[i][j] + Y[i][j];
            if (v >= mod) v -= mod;
            Z[i][j] = v;
        }
    }
    return Z;
}
vector<vector<ll>> sub(const vector<vector<ll>>& X, const vector<vector<ll>>& Y) {
    int n = X.size(), m = X[0].size();
    vector<vector<ll>> Z(n, vector<ll>(m));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ll v = X[i][j] - Y[i][j];
            if (v < 0) v += mod;
            Z[i][j] = v;
        }
    }
    return Z;
}
vector<vector<ll>> mul_cubic(const vector<vector<ll>>& A, const vector<vector<ll>>& B) {
    int n = A.size(), m = A[0].size(), k = B[0].size();
    vector<vector<ll>> C(n, vector<ll>(k, 0));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            ll aij = A[i][j];
            if (aij == 0) continue;
            for (int t = 0; t < k; t++) {
                C[i][t] += aij * B[j][t];
                C[i][t] %= mod;
            }
        }
    }
    return C;
}
vector<vector<ll>> strassen_rec(const vector<vector<ll>>& A, const vector<vector<ll>>& B, int cutoff) {
    int s = A.size();
    if (s <= cutoff) return mul_cubic(A, B);

    int h = s >> 1;
    // Extract submatrices
    vector<vector<ll>> A11(h, vector<ll>(h)), A12(h, vector<ll>(h)),
                       A21(h, vector<ll>(h)), A22(h, vector<ll>(h));
    vector<vector<ll>> B11(h, vector<ll>(h)), B12(h, vector<ll>(h)),
                       B21(h, vector<ll>(h)), B22(h, vector<ll>(h));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < h; j++) {
            A11[i][j] = A[i][j];
            A12[i][j] = A[i][j + h];
            A21[i][j] = A[i + h][j];
            A22[i][j] = A[i + h][j + h];
            B11[i][j] = B[i][j];
            B12[i][j] = B[i][j + h];
            B21[i][j] = B[i + h][j];
            B22[i][j] = B[i + h][j + h];
        }
    }

    // M1 = (A11 + A22) * (B11 + B22)
    auto M1 = strassen_rec(add(A11, A22), add(B11, B22), cutoff);
    // M2 = (A21 + A22) * B11
    auto M2 = strassen_rec(add(A21, A22), B11, cutoff);
    // M3 = A11 * (B12 - B22)
    auto M3 = strassen_rec(A11, sub(B12, B22), cutoff);
    // M4 = A22 * (B21 - B11)
    auto M4 = strassen_rec(A22, sub(B21, B11), cutoff);
    // M5 = (A11 + A12) * B22
    auto M5 = strassen_rec(add(A11, A12), B22, cutoff);
    // M6 = (A21 - A11) * (B11 + B12)
    auto M6 = strassen_rec(sub(A21, A11), add(B11, B12), cutoff);
    // M7 = (A12 - A22) * (B21 + B22)
    auto M7 = strassen_rec(sub(A12, A22), add(B21, B22), cutoff);

    // C11 = M1 + M4 - M5 + M7
    auto tmp1 = add(M1, M4);
    auto tmp2 = sub(tmp1, M5);
    vector<vector<ll>> C11 = add(tmp2, M7);
    // C12 = M3 + M5
    vector<vector<ll>> C12 = add(M3, M5);
    // C21 = M2 + M4
    vector<vector<ll>> C21 = add(M2, M4);
    // C22 = M1 - M2 + M3 + M6
    auto tmp3 = sub(M1, M2);
    auto tmp4 = add(tmp3, M3);
    vector<vector<ll>> C22 = add(tmp4, M6);

    // Assemble result
    vector<vector<ll>> C(s, vector<ll>(s));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < h; j++) {
            C[i][j] = C11[i][j];
            C[i][j + h] = C12[i][j];
            C[i + h][j] = C21[i][j];
            C[i + h][j + h] = C22[i][j];
        }
    }
    return C;
}
vector<vector<ll>> strassen(const vector<vector<ll>>& A, const vector<vector<ll>>& B, int cutoff = 64) {
    int n = A.size();
    int m = (n == 0) ? 0 : A[0].size();
    int k = B.empty() ? 0 : B[0].size();

    if (n == 0 || k == 0) {
        return vector<vector<ll>>(n, vector<ll>(k, 0));
    }
    if (m == 0) {
        return vector<vector<ll>>(n, vector<ll>(k, 0));
    }

    int sz = 1;
    int mx = max({n, m, k});
    while (sz < mx) sz <<= 1;

    vector<vector<ll>> Ap(sz, vector<ll>(sz, 0));
    vector<vector<ll>> Bp(sz, vector<ll>(sz, 0));

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            Ap[i][j] = A[i][j] % mod;
        }
    }
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < k; j++) {
            Bp[i][j] = B[i][j] % mod;
        }
    }

    vector<vector<ll>> Cp = strassen_rec(Ap, Bp, cutoff);
    vector<vector<ll>> C(n, vector<ll>(k));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < k; j++) {
            C[i][j] = Cp[i][j];
        }
    }
    return C;
}
