// x^k ≡ a (mod p) となる x を 1 つ返す (p は素数、k >= 0、0^0 = 1)。なければ -1
long long mod_kth_root(long long a, long long k, long long p) {
    using u64 = unsigned long long;
    const u64 m = p;
    auto mul = [&](u64 x, u64 y) -> u64 { return m >> 32 ? (u64)((unsigned __int128)x * y % m) : x * y % m; };
    auto pw = [&](u64 x, u64 e) {
        u64 r = 1;
        for (; e; e >>= 1, x = mul(x, x)) if (e & 1) r = mul(r, x);
        return r;
    };
    // x y ≡ 1 (mod n) となる 0 <= y < n (gcd(x, n) = 1)
    auto inv = [](long long x, long long n) {
        long long b = n, u = 1, v = 0;
        x %= n;
        while (b) {
            long long t = x / b;
            x -= t * b, swap(x, b);
            u -= t * v, swap(u, v);
        }
        u %= n;
        return u < 0 ? u + n : u;
    };
    // q 乗根 (q は素数で p - 1 を割り、c は q 乗剰余で 0 でない)。Adleman-Manders-Miller
    auto root = [&](u64 c, u64 q) {
        u64 t = m - 1, qs = 1;   // m - 1 = qs t (qs は q の冪)
        while (t % q == 0) t /= q, qs *= q;
        u64 r = pw(c, inv(q, t));             // r^q / c の位数は qs / q の約数
        u64 err = mul(pw(r, q), pw(c, m - 2));
        if (err == 1) return r;               // qs = q ならここで終わる
        u64 z = 2;
        while (pw(z, (m - 1) / q) == 1) z++;  // q 乗非剰余
        u64 gi = pw(pw(z, t), m - 2);         // 位数 qs の元の逆元
        u64 zeta = pw(gi, qs / q);            // 位数 q
        // zeta^j = h となる j を baby-step giant-step で
        u64 w = sqrtl(q) + 1;
        vector<pair<u64, u64>> baby(w);
        for (u64 j = 0, cur = 1; j < w; j++, cur = mul(cur, zeta)) baby[j] = {cur, j};
        sort(baby.begin(), baby.end());
        u64 giant = pw(zeta, q - w);          // zeta^(-w)
        auto dlog = [&](u64 h) {
            for (u64 i = 0;; i++, h = mul(h, giant)) {
                auto it = lower_bound(baby.begin(), baby.end(), pair<u64, u64>(h, 0));
                if (it != baby.end() && it->first == h) return i * w + it->second;
            }
        };
        while (err != 1) {
            // err の位数を q^i とし、err^(q^(i-1)) の成分を消す
            u64 e = err, prev = 1, qi = 1;
            while (e != 1) prev = e, e = pw(e, q), qi *= q;
            u64 b = pw(pw(gi, qs / qi / q), q - dlog(prev));   // prev = zeta^j に対し b^(q^i) = zeta^(-j)
            r = mul(r, b), err = mul(err, pw(b, q));
        }
        return r;
    };
    a %= p;
    if (a < 0) a += p;
    if (k == 0) return a == 1 ? 1 : -1;
    if (a == 0) return 0;
    long long g = gcd(k % (p - 1), p - 1);
    if (pw(a, (p - 1) / g) != 1) return -1;
    // b^g = a となる b を素因数ごとの根で求め、k u ≡ g (mod p - 1) の u で x = b^u
    u64 b = a;
    long long h = g;
    for (long long q = 2; q <= h / q; q += 1 + (q & 1)) {
        while (h % q == 0) h /= q, b = root(b, q);
    }
    if (h > 1) b = root(b, h);
    return pw(b, inv(k % (p - 1) / g, (p - 1) / g));
}
