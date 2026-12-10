namespace convolution_internal {
template <unsigned P>
unsigned pow_mod(unsigned long long a, unsigned long long e) {
    unsigned long long r = 1;
    for (a %= P; e; e >>= 1, a = a * a % P) if (e & 1) r = r * a % P;
    return r;
}

// P は 2^k (k >= 長さの log) を割り切る素数、G はその原始根
template <unsigned P, unsigned G>
void ntt(vector<unsigned>& a, bool inverse) {
    int n = a.size();
    for (int i = 1, j = 0; i < n; i++) {
        int bit = n >> 1;
        for (; j & bit; bit >>= 1) j ^= bit;
        j ^= bit;
        if (i < j) swap(a[i], a[j]);
    }
    vector<unsigned> ws;
    for (int len = 1; len < n; len <<= 1) {
        unsigned w = pow_mod<P>(G, (P - 1) / (2 * len));
        if (inverse) w = pow_mod<P>(w, P - 2);
        ws.assign(len, 1);
        for (int j = 1; j < len; j++) ws[j] = (unsigned long long)ws[j - 1] * w % P;
        for (int i = 0; i < n; i += 2 * len) {
            for (int j = 0; j < len; j++) {
                unsigned u = a[i + j], v = (unsigned long long)a[i + j + len] * ws[j] % P;
                a[i + j] = u + v >= P ? u + v - P : u + v;
                a[i + j + len] = u >= v ? u - v : u + P - v;
            }
        }
    }
    if (inverse) {
        unsigned ni = pow_mod<P>(n, P - 2);
        for (auto& x : a) x = (unsigned long long)x * ni % P;
    }
}

// a, b は mod P で正規化済み
template <unsigned P, unsigned G>
vector<unsigned> convolution(vector<unsigned> a, vector<unsigned> b) {
    int n = a.size(), m = b.size();
    if (n == 0 || m == 0) return {};
    if (min(n, m) <= 32) {
        vector<unsigned> c(n + m - 1, 0);
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < m; j++) c[i + j] = (c[i + j] + (unsigned long long)a[i] * b[j]) % P;
        }
        return c;
    }
    int sz = 1;
    while (sz < n + m - 1) sz <<= 1;
    a.resize(sz), b.resize(sz);
    ntt<P, G>(a, false), ntt<P, G>(b, false);
    for (int i = 0; i < sz; i++) a[i] = (unsigned long long)a[i] * b[i] % P;
    ntt<P, G>(a, true);
    a.resize(n + m - 1);
    return a;
}

constexpr unsigned P1 = 998244353, P2 = 167772161, P3 = 469762049;

template <unsigned P>
vector<unsigned> normalize(const vector<long long>& a) {
    vector<unsigned> r(a.size());
    for (int i = 0; i < (int)a.size(); i++) r[i] = (a[i] % (long long)P + P) % P;
    return r;
}

// 3 つの素数での値から、0 以上 P1 P2 P3 未満の値に戻す
inline __int128 garner(unsigned r1, unsigned r2, unsigned r3) {
    static const unsigned long long i1_2 = pow_mod<P2>(P1, P2 - 2);
    static const unsigned long long i12_3 = pow_mod<P3>((unsigned long long)P1 * P2 % P3, P3 - 2);
    unsigned long long k2 = (r2 + P2 - r1 % P2) % P2 * i1_2 % P2;
    unsigned long long x12 = r1 + (unsigned long long)P1 * k2;   // P1 P2 未満
    unsigned long long k3 = (r3 + P3 - x12 % P3) % P3 * i12_3 % P3;
    return (__int128)x12 + (__int128)P1 * P2 * k3;
}
}  // namespace convolution_internal

// c[k] = Σ a[i] b[k-i] (mod m)。m は任意 (998244353 なら NTT 1 回分)
vector<long long> convolution(const vector<long long>& a, const vector<long long>& b, long long m = 998244353) {
    using namespace convolution_internal;
    if (a.empty() || b.empty()) return {};
    if (m == P1) {
        auto c = convolution_internal::convolution<P1, 3>(normalize<P1>(a), normalize<P1>(b));
        return vector<long long>(c.begin(), c.end());
    }
    vector<long long> am(a.size()), bm(b.size());
    for (int i = 0; i < (int)a.size(); i++) am[i] = (a[i] % m + m) % m;
    for (int i = 0; i < (int)b.size(); i++) bm[i] = (b[i] % m + m) % m;
    auto c1 = convolution_internal::convolution<P1, 3>(normalize<P1>(am), normalize<P1>(bm));
    auto c2 = convolution_internal::convolution<P2, 3>(normalize<P2>(am), normalize<P2>(bm));
    auto c3 = convolution_internal::convolution<P3, 3>(normalize<P3>(am), normalize<P3>(bm));
    vector<long long> c(c1.size());
    for (int i = 0; i < (int)c.size(); i++) c[i] = (long long)(garner(c1[i], c2[i], c3[i]) % m);
    return c;
}

// 整数としての畳み込み (負の値もよい)。結果の各項の絶対値が long long に収まること
vector<long long> convolution_ll(const vector<long long>& a, const vector<long long>& b) {
    using namespace convolution_internal;
    if (a.empty() || b.empty()) return {};
    auto c1 = convolution_internal::convolution<P1, 3>(normalize<P1>(a), normalize<P1>(b));
    auto c2 = convolution_internal::convolution<P2, 3>(normalize<P2>(a), normalize<P2>(b));
    auto c3 = convolution_internal::convolution<P3, 3>(normalize<P3>(a), normalize<P3>(b));
    const __int128 M = (__int128)P1 * P2 * P3;
    vector<long long> c(c1.size());
    for (int i = 0; i < (int)c.size(); i++) {
        __int128 x = garner(c1[i], c2[i], c3[i]);
        if (x > M / 2) x -= M;
        c[i] = (long long)x;
    }
    return c;
}
