// 部分集合畳み込み h[S] = Σ_{T ⊆ S} f[T] g[S \ T] (mod 998244353)。ランク付きゼータ変換で O(2^n n^2)
vector<long long> subset_convolution(const vector<long long>& f, const vector<long long>& g) {
    const int N = f.size(), n = __builtin_ctz(N), K = n + 1;   // N = 2^n
    const unsigned M = mod;
    // a[S * K + k]: popcount(T) = k である T ⊆ S についての和
    vector<unsigned> a((size_t)N * K, 0), b((size_t)N * K, 0);
    for (int S = 0; S < N; S++) {
        a[(size_t)S * K + __builtin_popcount(S)] = f[S];
        b[(size_t)S * K + __builtin_popcount(S)] = g[S];
    }
    auto zeta = [&](vector<unsigned>& v, bool inverse) {
        for (int w = 1; w < N; w <<= 1) {
            for (int S = 0; S < N; S++) {
                if (!(S & w)) continue;
                unsigned* x = &v[(size_t)S * K];
                const unsigned* y = &v[(size_t)(S ^ w) * K];
                if (!inverse) {
                    for (int k = 0; k < K; k++) x[k] = x[k] + y[k] >= M ? x[k] + y[k] - M : x[k] + y[k];
                } else {
                    for (int k = 0; k < K; k++) x[k] = x[k] >= y[k] ? x[k] - y[k] : x[k] + M - y[k];
                }
            }
        }
    };
    zeta(a, false);
    zeta(b, false);
    // ランクについての多項式の積 (全ての k について計算する。popcount(S) だけでは逆変換が合わない)
    const unsigned long long LIM = 8ULL * M * M;
    vector<unsigned long long> tmp(K);
    for (int S = 0; S < N; S++) {
        const unsigned* x = &a[(size_t)S * K];
        const unsigned* y = &b[(size_t)S * K];
        for (int k = 0; k < K; k++) {
            unsigned long long acc = 0;
            for (int i = 0; i <= k; i++) {
                acc += (unsigned long long)x[i] * y[k - i];
                if (acc >= LIM) acc -= LIM;
            }
            tmp[k] = acc % M;
        }
        for (int k = 0; k < K; k++) a[(size_t)S * K + k] = tmp[k];
    }
    zeta(a, true);
    vector<long long> h(N);
    for (int S = 0; S < N; S++) h[S] = a[(size_t)S * K + __builtin_popcount(S)];
    return h;
}
