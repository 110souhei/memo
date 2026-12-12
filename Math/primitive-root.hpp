namespace primitive_root_internal {
using u64 = unsigned long long;

u64 mul(u64 a, u64 b, u64 m) { return (u64)((unsigned __int128)a * b % m); }

u64 pow_mod(u64 a, u64 e, u64 m) {
    u64 r = 1 % m;
    for (a %= m; e; e >>= 1, a = mul(a, a, m)) {
        if (e & 1) r = mul(r, a, m);
    }
    return r;
}

// n < 2^64 で決定的
bool is_prime(u64 n) {
    if (n < 2) return false;
    for (u64 p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    int s = __builtin_ctzll(n - 1);
    u64 d = (n - 1) >> s;
    for (u64 a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        u64 x = pow_mod(a, d, n);
        if (x == 1 || x == n - 1) continue;
        int r = 1;
        for (; r < s; r++) {
            x = mul(x, x, n);
            if (x == n - 1) break;
        }
        if (r == s) return false;
    }
    return true;
}

// n は小さい素因数を持たない合成数 (n < 2^63)。1 でも n でもない約数を返す
u64 rho(u64 n) {
    auto dif = [](u64 a, u64 b) { return a > b ? a - b : b - a; };
    for (u64 c = 1;; c++) {
        auto f = [&](u64 v) { return (mul(v, v, n) + c) % n; };
        u64 x = 2, y = 2, ys = 2, g = 1, q = 1;
        const int m = 128;
        for (int r = 1; g == 1; r <<= 1) {
            x = y;
            for (int i = 0; i < r; i++) y = f(y);
            for (int k = 0; k < r && g == 1; k += m) {
                ys = y;
                for (int i = 0; i < min(m, r - k); i++) {
                    y = f(y);
                    q = mul(q, dif(x, y), n);
                }
                g = gcd(q, n);
            }
        }
        if (g == n) {
            do {
                ys = f(ys);
                g = gcd(dif(x, ys), n);
            } while (g == 1);
        }
        if (g != n) return g;
    }
}

// {素数, 指数} の列 (昇順)
vector<pair<u64, int>> factorize(u64 n) {
    vector<u64> ps, st;
    for (u64 p = 2; p < 64 && p * p <= n; p++) {
        while (n % p == 0) ps.push_back(p), n /= p;
    }
    if (n > 1) st.push_back(n);
    while (!st.empty()) {
        u64 x = st.back();
        st.pop_back();
        if (is_prime(x)) {
            ps.push_back(x);
            continue;
        }
        u64 d = rho(x);
        st.push_back(d), st.push_back(x / d);
    }
    sort(ps.begin(), ps.end());
    vector<pair<u64, int>> res;
    for (u64 p : ps) {
        if (!res.empty() && res.back().first == p) res.back().second++;
        else res.emplace_back(p, 1);
    }
    return res;
}

// 素数 p を固定して p - 1 の素因数分解を一度だけ行う
struct PrimitiveRoot {
    u64 p;
    vector<pair<u64, int>> fs;  // p - 1 の素因数分解

    PrimitiveRoot(long long p) : p(p), fs(factorize(p - 1)) {}

    u64 normalize(long long x) const {
        long long r = x % (long long)p;
        return r < 0 ? r + p : r;
    }

    // x^d ≡ 1 (mod p) となる最小の d >= 1。x は p の倍数でない
    long long order(long long x) const {
        u64 a = normalize(x), res = 1;
        assert(a != 0);
        for (auto [q, e] : fs) {
            u64 qe = 1;
            for (int i = 0; i < e; i++) qe *= q;
            // y の位数は q の冪。q を何回掛けると 1 になるか
            u64 y = pow_mod(a, (p - 1) / qe, p);
            while (y != 1) y = pow_mod(y, q, p), res *= q;
        }
        return res;
    }

    bool is_primitive_root(long long g) const {
        u64 a = normalize(g);
        if (a == 0) return false;
        for (auto [q, e] : fs) {
            if (pow_mod(a, (p - 1) / q, p) == 1) return false;
        }
        return true;
    }

    // 最小の原始根
    long long root() const {
        for (long long g = 1;; g++) {
            if (is_primitive_root(g)) return g;
        }
    }
};
}  // namespace primitive_root_internal

using primitive_root_internal::PrimitiveRoot;

long long primitive_root(long long p) { return PrimitiveRoot(p).root(); }

long long multiplicative_order(long long x, long long p) { return PrimitiveRoot(p).order(x); }
