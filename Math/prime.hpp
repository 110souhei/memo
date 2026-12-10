struct Sieve {
    int n;
    vector<int> lpf, primes;   // lpf[x]: x の最小の素因数

    explicit Sieve(int n) : n(n), lpf(n + 1, 0) {
        for (int i = 2; i <= n; i++) {
            if (lpf[i] == 0) lpf[i] = i, primes.push_back(i);
            for (int p : primes) {
                if (p > lpf[i] || (long long)p * i > n) break;
                lpf[p * i] = p;
            }
        }
    }

    bool is_prime(int x) const { return x >= 2 && lpf[x] == x; }

    vector<pair<int, int>> factorize(int x) const {
        vector<pair<int, int>> res;
        while (x > 1) {
            int p = lpf[x], e = 0;
            while (x % p == 0) x /= p, e++;
            res.emplace_back(p, e);
        }
        return res;
    }

    vector<int> divisors(int x) const {
        vector<int> res = {1};
        for (auto [p, e] : factorize(x)) {
            int sz = res.size(), pk = 1;
            for (int k = 1; k <= e; k++) {
                pk *= p;
                for (int i = 0; i < sz; i++) res.push_back(res[i] * pk);
            }
        }
        sort(res.begin(), res.end());
        return res;
    }
};

bool is_prime(long long n) {
    if (n < 2) return false;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p == 0) return false;
    }
    return true;
}

vector<pair<long long, int>> factorize(long long n) {
    vector<pair<long long, int>> res;
    for (long long p = 2; p * p <= n; p++) {
        if (n % p) continue;
        int e = 0;
        while (n % p == 0) n /= p, e++;
        res.emplace_back(p, e);
    }
    if (n > 1) res.emplace_back(n, 1);
    return res;
}

vector<long long> divisors(long long n) {
    vector<long long> lo, hi;
    for (long long d = 1; d * d <= n; d++) {
        if (n % d) continue;
        lo.push_back(d);
        if (d != n / d) hi.push_back(n / d);
    }
    lo.insert(lo.end(), hi.rbegin(), hi.rend());
    return lo;
}

long long euler_phi(long long n) {
    long long res = n;
    for (auto [p, e] : factorize(n)) res = res / p * (p - 1);
    return res;
}
