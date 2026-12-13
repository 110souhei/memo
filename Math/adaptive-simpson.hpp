// 数値積分に関わる関数を提供します
//
// 修正点:
// - 必要な標準ヘッダを追加
// - std 実装を明示的に使用（std::swap, std::function, std::abs）
// - それ以外のアルゴリズムはそのままにしました
//

// Adaptive Simpson の実装
template <class F>
double integrate(F f, double a, double b, double eps = 1e-10) {
    if (a == b) return 0.0;

    bool rev = false;
    if (a > b) {
        rev = true;
        std::swap(a, b);
    }

    auto simpson = [](double a, double b, double fa, double fm, double fb) {
        return (b - a) / 6.0 * (fa + 4.0 * fm + fb);
    };

    double fa = f(a), fb = f(b);
    double m = (a + b) / 2.0;
    double fm = f(m);
    double S = simpson(a, b, fa, fm, fb);

    // 再帰的に分割していく関数
    std::function<double(double, double, double, double, double,
                         double, double, int)> rec =
        [&](double a1, double b1,
            double fa, double fm, double fb,
            double S1, double eps1, int depth) -> double {
            if (depth <= 0) return S1;  // 深さ上限に達したら
            double m = (a1 + b1) / 2.0;
            double fl = (a1 + m) / 2.0;
            double fr = (m + b1) / 2.0;
            double flv = f(fl), frv = f(fr);
            double SL = simpson(a1, m, fa, flv, fm);
            double SR = simpson(m, b1, fm, frv, fb);
            double diff = SL + SR - S1;
            if (std::abs(diff) <= 15.0 * eps1) {
                return SL + SR + diff / 15.0;  // Richardson 補正
            } else {
                double left  = rec(a1, m, fa, flv, fm, SL, eps1 / 2.0, depth - 1);
                double right = rec(m, b1, fm, frv, fb, SR, eps1 / 2.0, depth - 1);
                return left + right;
            }
        };
    double res = rec(a, b, fa, fm, fb, S, eps, 50);
    return rev ? -res : res;
}

// 5点 Gauss‑Legendre の複合積分
template <class F>
double gauss_legendre(F f, double a, double b, int pieces) {
    if (a == b) return 0.0;

    bool rev = false;
    if (a > b) {
        rev = true;
        std::swap(a, b);
    }

    const double nodes[5] = {
        -0.906179845938664,
        -0.538469310105683,
         0.0,
         0.538469310105683,
         0.906179845938664
    };
    const double weights[5] = {
        0.236926885056189,
        0.478628670499366,
        0.568888888888889,
        0.478628670499366,
        0.236926885056189
    };
    double h = (b - a) / pieces;
    double d = h / 2.0;
    double sum = 0.0;
    for (int i = 0; i < pieces; ++i) {
        double xl = a + i * h;
        double xr = xl + h;
        double c = (xl + xr) / 2.0;  // 中点
        for (int j = 0; j < 5; ++j) {
            sum += weights[j] * f(c + d * nodes[j]);
        }
    }
    double res = sum * d;
    return rev ? -res : res;
}
