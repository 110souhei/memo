// 実係数多項式の全根（複素数）をDurand–Kerner法で求める
// Input : a[i] は x^i の係数 (a[d] != 0)
// Output : すべての根を複素数で並べ替えたベクトル
//          - 実部で昇順、実部が 1e-6 以内で等しい場合は虚部で昇順
//          - 根の精度は 1e-14 以内に収束するまで 1000 反復、追加で Newton 法で 3 反復

vector<complex<double>> poly_roots(vector<double> a) {
    int d = (int)a.size() - 1;
    if (d <= 0) return {};

    // 多項式を単位係数に正規化
    double lead = a[d];
    for (int i = 0; i <= d; ++i) a[i] /= lead;      // a[d] == 1 になる

    // 1 + max |a_i| で初期球半径 R を決定
    double max_abs = 0.0;
    for (int i = 0; i < d; ++i) {
        max_abs = max(max_abs, fabs(a[i]));
    }
    const double R = 1.0 + max_abs;

    // 初期点を等間隔に配置しながら非対称角度でずらす
    const double PI = acos(-1.0);
    const double offset = 0.123456789;                 // 任意の非対称角度
    vector<complex<double>> root(d);
    for (int k = 0; k < d; ++k) {
        double ang = 2.0 * PI * k / d + offset;
        root[k] = polar(R, ang);
    }

    // 多項式の導関数係数ベクトル（単位係数のまま）
    vector<double> da(d);
    for (int i = 0; i < d; ++i) da[i] = (i + 1) * a[i + 1];

    // ポリオメトラル評価（次数 n の多項式 coef[0..n] を x で評価）
    auto eval_poly = [&](const vector<double> &coef, const complex<double> &x) {
        complex<double> val = 0;
        for (int i = (int)coef.size() - 1; i >= 0; --i) {
            val = val * x + coef[i];
        }
        return val;
    };

    // Durand–Kerner 反復
    const int MAX_ITERS = 1000;
    const double TOL = 1e-14;
    for (int it = 0; it < MAX_ITERS; ++it) {
        bool all_small = true;
        vector<complex<double>> new_root = root;
        for (int k = 0; k < d; ++k) {
            complex<double> pk = eval_poly(a, root[k]);          // P(z_k)
            complex<double> prod = 1.0;
            for (int i = 0; i < d; ++i) if (i != k) {
                prod *= (root[k] - root[i]);
            }
            if (abs(prod) < 1e-18) prod = complex<double>(1e-18, 0);    // 防止ゼロ除算
            complex<double> delta = pk / prod;
            new_root[k] = root[k] - delta;
            if (abs(delta) > TOL) all_small = false;
        }
        root.swap(new_root);
        if (all_small) break;
    }

    // Newton 法で 3 回追加
    for (int s = 0; s < 3; ++s) {
        for (int k = 0; k < d; ++k) {
            complex<double> pk = eval_poly(a, root[k]);
            complex<double> dpk = eval_poly(da, root[k]);
            if (abs(dpk) < 1e-18) dpk = complex<double>(1e-18, 0);
            root[k] -= pk / dpk;
        }
    }

    // ソート：実部で昇順、実部が 1e-6 内なら虚部で昇順
    sort(root.begin(), root.end(), [](const complex<double> &x,
                                     const complex<double> &y) {
        const double EPS = 1e-6;
        if (fabs(x.real() - y.real()) > EPS) return x.real() < y.real();
        return x.imag() < y.imag();
    });

    return root;
}
