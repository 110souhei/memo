// 1 次元凸関数・ユニモーダル関数の最小点探索アルゴリズム
// convex_argmin: 整数範囲 [lo, hi] で凸関数 f の最小値を持つ最小の整数 x を返す
// golden_section_min: 開区間 [lo, hi] 上のユニモーダル関数 f の最小点を二分探索で探す

template <class F>
long long convex_argmin(long long lo, long long hi, F f) {
    if (lo >= hi) return lo;
    while (lo < hi) {
        long long mid = lo + (hi - lo) / 2;          // mid < hi が保証される
        auto diff = f(mid + 1) - f(mid);            // f は比較可能な値を返す想定
        if (diff >= 0) hi = mid;                    // f が右に上がる、最小は左側か mid
        else          lo = mid + 1;                 // f が右に下がる、最小は右側
    }
    return lo;
}

template <class F>
double golden_section_min(double lo, double hi, F f, int iter = 100) {
    if (lo >= hi) return lo;
    const double phi = (sqrt(5.0) - 1.0) / 2.0;     // 約 0.618
    double a = lo, b = hi;
    double c = b - phi * (b - a);
    double d = a + phi * (b - a);
    double fc = f(c), fd = f(d);
    for (int i = 0; i < iter; ++i) {
        if (fc > fd) {                          // 最小は [c, b]
            a = c; fc = fd;
            c = d;
            d = a + phi * (b - a);
            fd = f(d);
        } else {                                // 最小は [a, d]
            b = d; fd = fc;
            d = c;
            c = b - phi * (b - a);
            fc = f(c);
        }
    }
    return (a + b) / 2.0;
}
