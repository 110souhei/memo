// トリダイアゴナル線形方程式をトーマス法で解くヘルパーと、周期境界に対するシャーマン・モリソン法
// 仕様: solve_tridiagonal, solve_cyclic_tridiagonal  (vector<double>)

vector<double> solve_tridiagonal(vector<double> a, vector<double> b, vector<double> c, vector<double> d) {
    int n = (int)d.size();
    vector<double> aa = a;                 // コピーは不要だが安定させるため
    vector<double> bb = b;
    vector<double> cc = c;
    vector<double> dd = d;
    if (n == 0) return vector<double>();
    // forward sweep
    for (int i = 1; i < n; ++i) {
        double w = aa[i] / bb[i - 1];
        bb[i] -= w * cc[i - 1];
        dd[i] -= w * dd[i - 1];
    }
    // back substitution
    vector<double> x(n);
    x[n - 1] = dd[n - 1] / bb[n - 1];
    for (int i = n - 2; i >= 0; --i) {
        x[i] = (dd[i] - cc[i] * x[i + 1]) / bb[i];
    }
    return x;
}

vector<double> solve_cyclic_tridiagonal(vector<double> a, vector<double> b, vector<double> c, vector<double> d) {
    int n = (int)d.size();                  // n >= 3 が保証される
    // 基本解: 期間境界を無視した tridiagonal 系
    vector<double> y = solve_tridiagonal(a, b, c, d);

    // 行列 T を用いて 2 つのベクトルを求める
    // RHS r1: a[0] が (0,0) にだけ
    vector<double> r1(n, 0.0);
    r1[0] = a[0];
    vector<double> z1 = solve_tridiagonal(a, b, c, r1);

    // RHS r2: c[n-1] が (n-1,n-1) にだけ
    vector<double> r2(n, 0.0);
    r2[n - 1] = c[n - 1];
    vector<double> z2 = solve_tridiagonal(a, b, c, r2);

    // 必要な要素を取り出す
    double y0   = y[0];
    double yN1  = y[n - 1];
    double z10  = z1[0];
    double z1N1 = z1[n - 1];
    double z20  = z2[0];
    double z2N1 = z2[n - 1];

    // B = I + V^T T^-1 U の 2x2 行列
    double B00 = 1.0 + z1N1; // 1 + v1^T z1
    double B01 = z2N1;       // v1^T z2
    double B10 = z10;        // v2^T z1
    double B11 = 1.0 + z20; // 1 + v2^T z2

    // 逆行列を直接求める（2x2 で簡単）
    double det = B00 * B11 - B01 * B10;
    // 検証用（問題設定では det は 0 にならない）
    assert(det != 0.0);

    // V^T y ベクトル
    double w0 = yN1; // y[n-1]
    double w1 = y0;  // y[0]

    // C * w  （C = B^-1）
    double t0 = ( B11 * w0 - B01 * w1) / det; // 第一成分
    double t1 = (-B10 * w0 + B00 * w1) / det; // 第二成分

    // 最終解
    vector<double> x(n);
    for (int i = 0; i < n; ++i) {
        x[i] = y[i] - t0 * z1[i] - t1 * z2[i];
    }
    return x;
}
