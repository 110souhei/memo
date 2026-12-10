// floor(n / i) (1 <= i <= n) が同じ値になる i の区間ごとに {値, l, r} を返す (i は [l, r))。値の降順、約 2√n 個
vector<tuple<long long, long long, long long>> enumerate_quotients(long long n) {
    vector<tuple<long long, long long, long long>> res;
    for (long long l = 1; l <= n;) {
        long long q = n / l, r = n / q + 1;
        res.emplace_back(q, l, r);
        l = r;
    }
    return res;
}

// floor(sqrt(n)) (n >= 0)
long long isqrt(long long n) {
    long long x = sqrtl((long double)n);
    while ((__int128)x * x > n) x--;
    while ((__int128)(x + 1) * (x + 1) <= n) x++;
    return x;
}
