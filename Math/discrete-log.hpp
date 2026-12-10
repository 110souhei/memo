// x^k ≡ y (mod m) となる最小の k >= 0。なければ -1 (0^0 = 1 とする)
long long discrete_log(long long x, long long y, long long m) {
    if (m == 1) return 0;
    x %= m, y %= m;
    long long k = 1, add = 0, g;
    // gcd(x, m) = 1 になるまで両辺を割る。k x^t ≡ y (mod m) の形にする
    while ((g = gcd(x, m)) > 1) {
        if (y == k) return add;
        if (y % g) return -1;
        y /= g, m /= g, add++;
        k = k * (x / g) % m;
    }
    long long n = sqrtl(m) + 1, xn = 1;
    for (int i = 0; i < n; i++) xn = xn * x % m;
    unordered_map<long long, long long> val;
    val.reserve(n * 2);
    for (long long q = 0, cur = y; q <= n; q++) {
        val[cur] = q;   // 同じ値なら大きい q を残す
        cur = cur * x % m;
    }
    for (long long p = 1, cur = k; p <= n; p++) {
        cur = cur * xn % m;
        auto it = val.find(cur);
        if (it != val.end()) return n * p - it->second + add;
    }
    return -1;
}
