long long floor_div(long long a, long long b) {
    if (b < 0) a = -a, b = -b;
    return a >= 0 ? a / b : -((-a + b - 1) / b);
}

long long ceil_div(long long a, long long b) {
    if (b < 0) a = -a, b = -b;
    return a >= 0 ? (a + b - 1) / b : -((-a) / b);
}

long long floor_sum(long long n, long long m, long long a, long long b) {
    unsigned long long ans = 0;
    if (a < 0 || a >= m) {
        long long a2 = a % m;
        if (a2 < 0) a2 += m;
        ans += (unsigned long long)n * (unsigned long long)(n - 1) / 2 * (unsigned long long)((a - a2) / m);
        a = a2;
    }
    if (b < 0 || b >= m) {
        long long b2 = b % m;
        if (b2 < 0) b2 += m;
        ans += (unsigned long long)n * (unsigned long long)((b - b2) / m);
        b = b2;
    }
    unsigned long long un = n, um = m, ua = a, ub = b;
    while (true) {
        if (ua >= um) {
            ans += un * (un - 1) / 2 * (ua / um);
            ua %= um;
        }
        if (ub >= um) {
            ans += un * (ub / um);
            ub %= um;
        }
        unsigned long long y = ua * un + ub;
        if (y < um) break;
        un = y / um, ub = y % um;
        swap(um, ua);
    }
    return (long long)ans;
}
