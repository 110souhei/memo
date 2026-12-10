unsigned long long mul_mod64(unsigned long long a, unsigned long long b, unsigned long long m) {
    return (unsigned long long)((__uint128_t)a * b % m);
}

unsigned long long pow_mod64(unsigned long long a, unsigned long long e, unsigned long long m) {
    unsigned long long r = 1 % m;
    a %= m;
    for (; e; e >>= 1, a = mul_mod64(a, a, m)) {
        if (e & 1) r = mul_mod64(r, a, m);
    }
    return r;
}

bool miller_rabin(unsigned long long n) {
    if (n < 2) return false;
    for (unsigned long long p : {2, 3, 5, 7, 11, 13, 17, 19, 23, 29, 31, 37}) {
        if (n % p == 0) return n == p;
    }
    unsigned long long d = n - 1;
    int s = 0;
    while (d % 2 == 0) d /= 2, s++;
    for (unsigned long long a : {2ULL, 325ULL, 9375ULL, 28178ULL, 450775ULL, 9780504ULL, 1795265022ULL}) {
        if (a % n == 0) continue;
        unsigned long long x = pow_mod64(a, d, n);
        if (x == 1 || x == n - 1) continue;
        bool composite = true;
        for (int r = 1; r < s; r++) {
            x = mul_mod64(x, x, n);
            if (x == n - 1) {
                composite = false;
                break;
            }
        }
        if (composite) return false;
    }
    return true;
}

unsigned long long pollard_rho(unsigned long long n) {
    if (n % 2 == 0) return 2;
    static mt19937_64 rng(chrono::steady_clock::now().time_since_epoch().count());
    auto dif = [](unsigned long long a, unsigned long long b) { return a > b ? a - b : b - a; };
    while (true) {
        unsigned long long c = rng() % (n - 1) + 1, y = rng() % n, x = y, ys = y, g = 1, q = 1;
        auto f = [&](unsigned long long v) { return (mul_mod64(v, v, n) + c) % n; };
        const int m = 128;
        for (int r = 1; g == 1; r <<= 1) {
            x = y;
            for (int i = 0; i < r; i++) y = f(y);
            for (int k = 0; k < r && g == 1; k += m) {
                ys = y;
                for (int i = 0; i < min(m, r - k); i++) {
                    y = f(y);
                    q = mul_mod64(q, dif(x, y), n);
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

vector<pair<long long, int>> pollard_factorize(long long n) {
    vector<unsigned long long> ps;
    for (unsigned long long p = 2; p < 100 && (long long)(p * p) <= n; p++) {
        while (n % p == 0) ps.push_back(p), n /= p;
    }
    vector<unsigned long long> st;
    if (n > 1) st.push_back(n);
    while (!st.empty()) {
        unsigned long long x = st.back();
        st.pop_back();
        if (x == 1) continue;
        if (miller_rabin(x)) {
            ps.push_back(x);
            continue;
        }
        unsigned long long d = pollard_rho(x);
        st.push_back(d), st.push_back(x / d);
    }
    sort(ps.begin(), ps.end());
    vector<pair<long long, int>> res;
    for (auto p : ps) {
        if (!res.empty() && res.back().first == (long long)p) res.back().second++;
        else res.emplace_back(p, 1);
    }
    return res;
}
