// 素数 p を法とする二項係数 (Lucas の定理)。前計算 O(p)、1 回 O(log_p n)
struct Lucas {
    int p;
    vector<int> fact, inv_fact;

    explicit Lucas(int p) : p(p), fact(p), inv_fact(p) {
        fact[0] = 1;
        for (int i = 1; i < p; i++) fact[i] = (long long)fact[i - 1] * i % p;
        inv_fact[p - 1] = p == 1 ? 0 : pow_(fact[p - 1], p - 2);
        for (int i = p - 1; i > 0; i--) inv_fact[i - 1] = (long long)inv_fact[i] * i % p;
    }

    // C(n, k) mod p (0 <= n, k。k > n なら 0)
    int C(long long n, long long k) const {
        if (k < 0 || k > n) return 0;
        long long res = 1;
        while (n > 0 || k > 0) {
            int a = n % p, b = k % p;
            if (b > a) return 0;
            res = res * fact[a] % p * inv_fact[b] % p * inv_fact[a - b] % p;
            n /= p, k /= p;
        }
        return res;
    }

private:
    int pow_(long long x, long long e) const {
        long long r = 1;
        for (x %= p; e; e >>= 1, x = x * x % p) if (e & 1) r = r * x % p;
        return r;
    }
};
