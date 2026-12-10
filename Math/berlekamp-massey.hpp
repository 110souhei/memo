// a の最短の線形漸化式 a[i] = Σ_{j=1}^{L} c[j-1] a[i-j] (L <= i < N) の係数 c (長さ L)。O(N^2)
template <typename T>
vector<T> berlekamp_massey(const vector<T>& a) {
    int n = a.size(), L = 0, m = 1;
    vector<T> C = {T(1)}, B = {T(1)};
    T b = T(1);
    for (int i = 0; i < n; i++) {
        T d = a[i];
        for (int j = 1; j <= L; j++) d += C[j] * a[i - j];
        if (d == T(0)) {
            m++;
            continue;
        }
        vector<T> old = C;
        T coef = d / b;
        if (C.size() < B.size() + m) C.resize(B.size() + m, T(0));
        for (int j = 0; j < (int)B.size(); j++) C[j + m] -= coef * B[j];
        if (2 * L <= i) {
            L = i + 1 - L, B = old, b = d, m = 1;
        } else {
            m++;
        }
    }
    C.resize(L + 1, T(0));
    vector<T> c(L);
    for (int j = 1; j <= L; j++) c[j - 1] = -C[j];
    return c;
}

// a[i] = Σ_{j=1}^{L} c[j-1] a[i-j] で決まる数列の第 n 項 (0 始まり)。a は先頭 L 項以上。O(L^2 log n)
template <typename T>
T linear_recurrence_nth(const vector<T>& a, const vector<T>& c, long long n) {
    int L = c.size();
    if (n < (int)a.size()) return a[n];
    if (L == 0) return T(0);
    // x^n mod (x^L - Σ c[j-1] x^{L-j}) を求める
    auto reduce = [&](vector<T>& p) {
        for (int i = (int)p.size() - 1; i >= L; i--) {
            if (p[i] == T(0)) continue;
            for (int j = 1; j <= L; j++) p[i - j] += p[i] * c[j - 1];
        }
        p.resize(L);
    };
    vector<T> r(L, T(0));
    r[0] = T(1);
    for (int bit = 62; bit >= 0; bit--) {
        vector<T> s(2 * L, T(0));
        for (int i = 0; i < L; i++) {
            if (r[i] == T(0)) continue;
            for (int j = 0; j < L; j++) s[i + j] += r[i] * r[j];
        }
        if (n >> bit & 1) s.insert(s.begin(), T(0));   // x を掛ける
        reduce(s);
        r = s;
    }
    T res = T(0);
    for (int i = 0; i < L; i++) res += r[i] * a[i];
    return res;
}
