struct BinomialArbitraryMod {
    // m の素因数 p ごとの情報 (pq = p^q)
    struct PrimePower {
        int p, q, pq;
        long long coef;     // 中国剰余定理の係数 (mod pq で 1、mod m/pq で 0)
        vector<int> f, fi;  // f[i] = (i 以下で p の倍数でないものの積) mod pq、fi はその逆元
    };
    int m;
    vector<PrimePower> pps;

    explicit BinomialArbitraryMod(int m, long long max_n = LLONG_MAX) : m(m) {
        int x = m;
        for (int p = 2; p <= x / p; p++) if (x % p == 0) add_prime(x, p, max_n);
        if (x > 1) add_prime(x, x, max_n);
    }

    int C(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        long long res = 0;
        for (const PrimePower& a : pps) res = (res + a.coef * C_pq(a, n, k)) % m;
        return res;
    }

private:
    void add_prime(int& x, int p, long long max_n) {
        PrimePower a{p, 0, 1, 0, {}, {}};
        while (x % p == 0) x /= p, a.q++, a.pq *= p;
        int r = m / a.pq;
        a.coef = (long long)r * inv(r % a.pq, a.pq) % m;

        int sz = min<long long>(a.pq - 1, max_n) + 1;
        a.f.resize(sz), a.fi.resize(sz);
        a.f[0] = 1;
        for (int i = 1; i < sz; i++) a.f[i] = i % p ? (long long)a.f[i - 1] * i % a.pq : a.f[i - 1];
        a.fi[sz - 1] = inv(a.f[sz - 1], a.pq);
        for (int i = sz - 1; i > 0; i--) a.fi[i - 1] = i % p ? (long long)a.fi[i] * i % a.pq : a.fi[i];
        pps.push_back(move(a));
    }

    // C(n, k) mod p^q (Granville の定理)
    static int C_pq(const PrimePower& a, long long n, long long k) {
        long long l = n - k, res = 1;
        int e = 0, s = 0;  // e: C(n, k) が p で割れる回数、s: -1 を掛ける回数
        for (int i = 1; n > 0; i++) {
            res = res * a.f[n % a.pq] % a.pq * a.fi[k % a.pq] % a.pq * a.fi[l % a.pq] % a.pq;
            n /= a.p, k /= a.p, l /= a.p;
            int carry = n - k - l;  // 0 か 1
            e += carry;
            if (i >= a.q) s += carry;
            if (e >= a.q) return 0;
        }
        while (e--) res = res * a.p % a.pq;
        // p の倍数を除いた (p^q)! は p = 2 なら 1、奇素数なら -1。4 だけは -1 だが、s > 0 なら res が偶数で符号によらない
        return a.p != 2 && s % 2 ? (a.pq - res) % a.pq : res;
    }

    // x^{-1} mod md (gcd(x, md) = 1、md >= 2)
    static long long inv(long long x, long long md) {
        long long y = md, u = 1, v = 0;
        while (y) {
            long long t = x / y;
            swap(x -= t * y, y), swap(u -= t * v, v);
        }
        return u < 0 ? u + md : u;
    }
};
