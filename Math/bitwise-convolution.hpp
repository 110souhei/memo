// f のサイズは 2 の冪。以下の変換はすべてその場で O(N log N)

// f[S] <- Σ_{T ⊆ S} f[T]
template <typename T>
void subset_zeta(vector<T>& f) {
    int n = f.size();
    for (int w = 1; w < n; w <<= 1) {
        for (int s = 0; s < n; s++) if (s & w) f[s] += f[s ^ w];
    }
}

// subset_zeta の逆
template <typename T>
void subset_mobius(vector<T>& f) {
    int n = f.size();
    for (int w = 1; w < n; w <<= 1) {
        for (int s = 0; s < n; s++) if (s & w) f[s] -= f[s ^ w];
    }
}

// f[S] <- Σ_{T ⊇ S} f[T]
template <typename T>
void superset_zeta(vector<T>& f) {
    int n = f.size();
    for (int w = 1; w < n; w <<= 1) {
        for (int s = 0; s < n; s++) if (!(s & w)) f[s] += f[s | w];
    }
}

// superset_zeta の逆
template <typename T>
void superset_mobius(vector<T>& f) {
    int n = f.size();
    for (int w = 1; w < n; w <<= 1) {
        for (int s = 0; s < n; s++) if (!(s & w)) f[s] -= f[s | w];
    }
}

// アダマール変換。inverse なら最後に N で割る
template <typename T>
void walsh_hadamard(vector<T>& f, bool inverse = false) {
    int n = f.size();
    for (int w = 1; w < n; w <<= 1) {
        for (int s = 0; s < n; s++) {
            if (s & w) continue;
            T x = f[s], y = f[s | w];
            f[s] = x + y, f[s | w] = x - y;
        }
    }
    if (inverse) {
        T tn = T(n);
        for (auto& x : f) x /= tn;
    }
}

// c[k] = Σ_{i & j = k} a[i] b[j]
template <typename T>
vector<T> and_convolution(vector<T> a, vector<T> b) {
    superset_zeta(a), superset_zeta(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    superset_mobius(a);
    return a;
}

// c[k] = Σ_{i | j = k} a[i] b[j]
template <typename T>
vector<T> or_convolution(vector<T> a, vector<T> b) {
    subset_zeta(a), subset_zeta(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    subset_mobius(a);
    return a;
}

// c[k] = Σ_{i ^ j = k} a[i] b[j]
template <typename T>
vector<T> xor_convolution(vector<T> a, vector<T> b) {
    walsh_hadamard(a), walsh_hadamard(b);
    for (int i = 0; i < (int)a.size(); i++) a[i] *= b[i];
    walsh_hadamard(a, true);
    return a;
}

// c[S] = Σ_{T ⊆ S} a[T] b[S \ T]。O(N log^2 N)
template <typename T>
vector<T> subset_convolution(const vector<T>& a, const vector<T>& b) {
    int n = a.size(), k = __builtin_ctz(n);
    vector<vector<T>> ra(k + 1, vector<T>(n, T(0))), rb = ra;
    for (int s = 0; s < n; s++) {
        int p = __builtin_popcount(s);
        ra[p][s] = a[s], rb[p][s] = b[s];
    }
    for (int i = 0; i <= k; i++) subset_zeta(ra[i]), subset_zeta(rb[i]);
    vector<T> c(n, T(0));
    vector<T> rc(n);
    for (int p = 0; p <= k; p++) {
        fill(rc.begin(), rc.end(), T(0));
        for (int i = 0; i <= p; i++) {
            for (int s = 0; s < n; s++) rc[s] += ra[i][s] * rb[p - i][s];
        }
        subset_mobius(rc);
        for (int s = 0; s < n; s++) {
            if (__builtin_popcount(s) == p) c[s] = rc[s];
        }
    }
    return c;
}
