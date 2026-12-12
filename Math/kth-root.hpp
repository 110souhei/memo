// x^k <= a となる最大の x (0 <= a < 2^64, k >= 1)
unsigned long long kth_root_floor(unsigned long long a, unsigned long long k) {
    if (k == 1 || a <= 1) return a;
    if (k >= 64) return 1;
    // x^k <= a か (途中であふれたら false)
    auto ok = [&](unsigned long long x) {
        unsigned long long r = 1;
        for (unsigned long long i = 0; i < k; i++) {
            if (__builtin_mul_overflow(r, x, &r) || r > a) return false;
        }
        return true;
    };
    // 浮動小数の近似を整数で直す (k >= 2 なので x <= 2^32)
    unsigned long long x = powl((long double)a, 1.0L / k);
    while (!ok(x)) x--;
    while (ok(x + 1)) x++;
    return x;
}
