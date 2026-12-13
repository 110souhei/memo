// 線形 Sieve（Linear Sieve）で素数、最小素因数・オイラー関数・モビウス関数を O(n) で算出

struct LinearSieve {
    int n;                         // 上限
    vector<int> primes;            // n 以下の全素数
    vector<int> spf;               // spf[i]: i の最小素因数
    vector<int> phi;               // φ[i]: オイラーのトーテント関数
    vector<int> mu;                // μ[i]: モビウス関数

    explicit LinearSieve(int n_) : n(n_) {
        spf.assign(n + 1, 0);
        phi.assign(n + 1, 0);
        mu.assign(n + 1, 0);
        if (n >= 1) {
            spf[1] = 1;
            phi[1] = 1;
            mu[1] = 1;
        }

        for (int i = 2; i <= n; ++i) {
            if (spf[i] == 0) {                 // i は素数
                spf[i] = i;
                primes.push_back(i);
                phi[i] = i - 1;               // φ(p) = p-1
                mu[i] = -1;                   // μ(p) = -1
            }
            for (int p : primes) {
                long long v = 1LL * i * p;
                if (v > n) break;
                spf[v] = p;
                if (i % p == 0) {              // p は i の最小素因数
                    phi[v] = phi[i] * p;      // φ(i·p) = φ(i)·p
                    mu[v] = 0;                // p^2 が割るので μ = 0
                    break;
                } else {                       // p は i の最小素因数ではない
                    phi[v] = phi[i] * (p - 1);// φ(i·p) = φ(i)·(p-1)
                    mu[v] = -mu[i];           // μ(i·p) = -μ(i)
                }
            }
        }
    }

    // 1 <= x <= n の prime factorization （(prime, exponent) ascending)
    vector<pair<int, int>> factorize(int x) const {
        vector<pair<int, int>> res;
        if (x <= 1) return res;
        while (x > 1) {
            int p = spf[x];
            int cnt = 0;
            while (x % p == 0) {
                x /= p;
                ++cnt;
            }
            res.emplace_back(p, cnt);
        }
        return res;
    }
};
