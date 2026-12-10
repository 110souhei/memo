// x^2 ≡ a (mod p) となる x のうち小さいほう (p は素数)。なければ -1。Tonelli-Shanks 法
long long mod_sqrt(long long a, long long p) {
    auto mul = [&](long long x, long long y) { return (long long)((__int128)x * y % p); };
    auto pw = [&](long long x, long long e) {
        long long r = 1;
        for (; e; e >>= 1, x = mul(x, x)) if (e & 1) r = mul(r, x);
        return r;
    };
    a %= p;
    if (a < 0) a += p;
    if (a == 0 || p == 2) return a;
    if (pw(a, (p - 1) / 2) != 1) return -1;
    long long q = p - 1;
    int s = 0;
    while (q % 2 == 0) q /= 2, s++;
    long long z = 2;
    while (pw(z, (p - 1) / 2) == 1) z++;   // 平方非剰余
    long long c = pw(z, q), t = pw(a, q), r = pw(a, (q + 1) / 2);
    int m = s;
    while (t != 1) {
        int i = 0;
        for (long long u = t; u != 1; u = mul(u, u)) i++;
        long long b = c;
        for (int j = 0; j < m - i - 1; j++) b = mul(b, b);
        m = i, c = mul(b, b), t = mul(t, c), r = mul(r, b);
    }
    return min(r, p - r);
}
