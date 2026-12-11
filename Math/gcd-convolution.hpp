// 添字 1..N を使う (f のサイズは N + 1)。f[0] は変換では触らない
// 素数 p ごとに添字 i と i p の間で足し引きするので O(N log log N)

// n 以下の素数 (エラトステネスの篩)
vector<int> zeta_primes(int n) {
    vector<int> ps;
    vector<char> comp(n + 1, 0);
    for (int i = 2; i <= n; i++) {
        if (comp[i]) continue;
        ps.push_back(i);
        for (long long j = (long long)i * i; j <= n; j += i) comp[j] = 1;
    }
    return ps;
}

// f[d] <- Σ_{d | m} f[m]
template <typename T>
void multiple_zeta(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : zeta_primes(n)) {
        for (int i = n / p; i >= 1; i--) f[i] += f[i * p];
    }
}

// multiple_zeta の逆
template <typename T>
void multiple_mobius(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : zeta_primes(n)) {
        for (int i = 1; i <= n / p; i++) f[i] -= f[i * p];
    }
}

// f[n] <- Σ_{d | n} f[d]
template <typename T>
void divisor_zeta(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : zeta_primes(n)) {
        for (int i = 1; i <= n / p; i++) f[i * p] += f[i];
    }
}

// divisor_zeta の逆
template <typename T>
void divisor_mobius(vector<T>& f) {
    int n = (int)f.size() - 1;
    for (int p : zeta_primes(n)) {
        for (int i = n / p; i >= 1; i--) f[i * p] -= f[i];
    }
}

// c[k] = Σ_{gcd(i, j) = k} a[i] b[j]。サイズが違えば大きいほうに 0 を足して揃える。c[0] = 0
template <typename T>
vector<T> gcd_convolution(vector<T> a, vector<T> b) {
    size_t n = max(a.size(), b.size());
    if (n == 0) return {};
    a.resize(n, T(0)), b.resize(n, T(0));
    multiple_zeta(a), multiple_zeta(b);
    for (size_t i = 1; i < n; i++) a[i] *= b[i];
    multiple_mobius(a);
    a[0] = T(0);
    return a;
}

// c[k] = Σ_{lcm(i, j) = k} a[i] b[j] (k <= N)。サイズが違えば大きいほうに 0 を足して揃える。c[0] = 0
template <typename T>
vector<T> lcm_convolution(vector<T> a, vector<T> b) {
    size_t n = max(a.size(), b.size());
    if (n == 0) return {};
    a.resize(n, T(0)), b.resize(n, T(0));
    divisor_zeta(a), divisor_zeta(b);
    for (size_t i = 1; i < n; i++) a[i] *= b[i];
    divisor_mobius(a);
    a[0] = T(0);
    return a;
}
