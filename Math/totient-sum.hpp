// totient-sum.hpp : sum of Euler's totient up to N modulo 998244353

inline long long totient_sum(long long N) {
    if (N <= 0) return 0;
    const long long inv2 = (mod + 1) / 2;           // inverse of 2 modulo mod

    // --- 1. precompute phi up to L ---------------------------------------
    long long L = (long long)(pow((double)N, 2.0 / 3.0)) + 1;
    if (L > N) L = N;                               // for very small N

    vector<int> phi(L + 1);
    vector<int> primes;
    vector<bool> is_comp(L + 1, false);
    phi[1] = 1;
    for (long long i = 2; i <= L; ++i) {
        if (!is_comp[i]) {
            primes.push_back((int)i);
            phi[i] = (int)(i - 1);
        }
        for (int p : primes) {
            long long v = i * (long long)p;
            if (v > L) break;
            is_comp[v] = true;
            if (i % p == 0) {
                phi[v] = phi[i] * (long long)p;
                break;
            } else {
                phi[v] = phi[i] * (long long)(p - 1);
            }
        }
    }

    // prefix sums of phi modulo mod
    vector<long long> pref(L + 1, 0);
    for (long long i = 1; i <= L; ++i) {
        pref[i] = (pref[i - 1] + phi[i]) % mod;
    }

    if (N <= L) return pref[N];

    // --- 2. build list of distinct values > L ----------------------------------
    vector<long long> vals;
    for (long long k = 1; k <= N; ) {
        long long val = N / k;
        long long nextk = N / val + 1;
        if (val > L) vals.push_back(val);
        k = nextk;
    }
    sort(vals.begin(), vals.end());                 // ascending
    vals.erase(unique(vals.begin(), vals.end()), vals.end());
    vector<long long> memo(vals.size(), -1);        // -1 means not yet computed

    // --- 3. recursive calculation with memoization --------------------------------
    auto mul_mod = [&](long long a, long long b) -> long long {
        return (long long)((__int128)a * b % mod);
    };

    std::function<long long(long long)> calc = [&](long long n) -> long long {
        if (n <= L) return pref[n];
        size_t idx = lower_bound(vals.begin(), vals.end(), n) - vals.begin();
        long long &res_ref = memo[idx];
        if (res_ref != -1) return res_ref;

        long long res = mul_mod(n % mod, (n + 1) % mod);
        res = mul_mod(res, inv2);          // n(n+1)/2 % mod

        for (long long i = 2; i <= n; ) {
            long long q = n / i;
            long long last = n / q;
            long long cnt = (last - i + 1) % mod;
            long long sub = mul_mod(cnt, calc(q));
            res -= sub;
            if (res < 0) res += mod;
            i = last + 1;
        }
        res_ref = res;
        return res;
    };

    return calc(N);
}
