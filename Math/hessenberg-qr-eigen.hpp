// 一般の実正方行列の固有値 (複素共役の組を含む) を O(n^3) で求める。
// ハウスホルダー変換で上ヘッセンベルグ形にしたあと、Francis のダブルシフト QR 法 (EISPACK の hqr) で減次しながら求める。
// 戻り値は実部の昇順 (差が 1e-9 以内なら同じとみなす)、次に虚部の昇順。
vector<complex<double>> eigenvalues(vector<vector<double>> mat) {
    int n = mat.size();
    if (n == 0) return {};
    // 0. 平衡化 (EISPACK の balanc): 2 の冪の対角行列で相似変換し、各行と列の大きさをそろえて丸め誤差を減らす
    for (bool done = false; !done;) {
        done = true;
        for (int i = 0; i < n; i++) {
            double c = 0, r = 0;
            for (int j = 0; j < n; j++)
                if (j != i) c += fabs(mat[j][i]), r += fabs(mat[i][j]);
            if (c == 0 || r == 0) continue;
            double g = r / 2, f = 1, s = c + r;
            while (c < g) f *= 2, c *= 4;
            g = r * 2;
            while (c > g) f /= 2, c /= 4;
            if ((c + r) / f < 0.95 * s) {
                done = false;
                for (int j = 0; j < n; j++) mat[i][j] /= f;
                for (int j = 0; j < n; j++) mat[j][i] *= f;
            }
        }
    }
    // 1. ハウスホルダー変換で上ヘッセンベルグ形へ
    for (int k = 0; k + 2 < n; k++) {
        double alpha = 0;
        for (int i = k + 1; i < n; i++) alpha += mat[i][k] * mat[i][k];
        alpha = sqrt(alpha);
        if (alpha < 1e-300) continue;
        if (mat[k + 1][k] > 0) alpha = -alpha;
        vector<double> v(n, 0.0);
        v[k + 1] = mat[k + 1][k] - alpha;
        for (int i = k + 2; i < n; i++) v[i] = mat[i][k];
        double vv = 0;
        for (int i = k + 1; i < n; i++) vv += v[i] * v[i];
        if (vv < 1e-300) continue;
        for (int j = 0; j < n; j++) {   // 左から H = I - 2 v v^T / (v^T v)
            double s = 0;
            for (int i = k + 1; i < n; i++) s += v[i] * mat[i][j];
            s = 2 * s / vv;
            for (int i = k + 1; i < n; i++) mat[i][j] -= s * v[i];
        }
        for (int i = 0; i < n; i++) {   // 右から H
            double s = 0;
            for (int j = k + 1; j < n; j++) s += mat[i][j] * v[j];
            s = 2 * s / vv;
            for (int j = k + 1; j < n; j++) mat[i][j] -= s * v[j];
        }
        for (int i = k + 2; i < n; i++) mat[i][k] = 0;
    }
    // 2. hqr (Numerical Recipes の 1-indexed の形をそのまま使う)
    vector<vector<double>> a(n + 1, vector<double>(n + 1, 0.0));
    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++) a[i + 1][j + 1] = mat[i][j];
    vector<double> wr(n + 1), wi(n + 1);
    auto SIGN = [](double x, double y) { return y >= 0 ? fabs(x) : -fabs(x); };
    double anorm = 0;
    for (int i = 1; i <= n; i++)
        for (int j = max(i - 1, 1); j <= n; j++) anorm += fabs(a[i][j]);
    int nn = n, l = 1;
    double t = 0, p = 0, q = 0, r = 0, s = 0, w = 0, x = 0, y = 0, z = 0;
    while (nn >= 1) {
        int its = 0;
        do {
            for (l = nn; l >= 2; l--) {
                s = fabs(a[l - 1][l - 1]) + fabs(a[l][l]);
                if (s == 0.0) s = anorm;
                if (fabs(a[l][l - 1]) + s == s) { a[l][l - 1] = 0.0; break; }
            }
            x = a[nn][nn];
            if (l == nn) {   // 実固有値 1 個
                wr[nn] = x + t;
                wi[nn--] = 0.0;
            } else {
                y = a[nn - 1][nn - 1];
                w = a[nn][nn - 1] * a[nn - 1][nn];
                if (l == nn - 1) {   // 2 x 2 のブロック
                    p = 0.5 * (y - x);
                    q = p * p + w;
                    z = sqrt(fabs(q));
                    x += t;
                    if (q >= 0.0) {
                        z = p + SIGN(z, p);
                        wr[nn - 1] = wr[nn] = x + z;
                        if (z != 0.0) wr[nn] = x - w / z;
                        wi[nn - 1] = wi[nn] = 0.0;
                    } else {
                        wr[nn - 1] = wr[nn] = x + p;
                        wi[nn - 1] = -(wi[nn] = z);
                    }
                    nn -= 2;
                } else {
                    if (its == 60) {   // 収束しない: 残りは対角成分で打ち切る
                        for (int i = 1; i <= nn; i++) { wr[i] = a[i][i] + t; wi[i] = 0; }
                        nn = 0;
                        break;
                    }
                    if (its == 10 || its == 20) {   // 例外シフト
                        t += x;
                        for (int i = 1; i <= nn; i++) a[i][i] -= x;
                        s = fabs(a[nn][nn - 1]) + fabs(a[nn - 1][nn - 2]);
                        y = x = 0.75 * s;
                        w = -0.4375 * s * s;
                    }
                    ++its;
                    int m;
                    for (m = nn - 2; m >= l; m--) {
                        z = a[m][m];
                        r = x - z;
                        s = y - z;
                        p = (r * s - w) / a[m + 1][m] + a[m][m + 1];
                        q = a[m + 1][m + 1] - z - r - s;
                        r = a[m + 2][m + 1];
                        s = fabs(p) + fabs(q) + fabs(r);
                        p /= s, q /= s, r /= s;
                        if (m == l) break;
                        double u = fabs(a[m][m - 1]) * (fabs(q) + fabs(r));
                        double vv = fabs(p) * (fabs(a[m - 1][m - 1]) + fabs(z) + fabs(a[m + 1][m + 1]));
                        if (u + vv == vv) break;
                    }
                    for (int i = m + 2; i <= nn; i++) {
                        a[i][i - 2] = 0.0;
                        if (i != m + 2) a[i][i - 3] = 0.0;
                    }
                    for (int k = m; k <= nn - 1; k++) {
                        if (k != m) {
                            p = a[k][k - 1];
                            q = a[k + 1][k - 1];
                            r = 0.0;
                            if (k != nn - 1) r = a[k + 2][k - 1];
                            if ((x = fabs(p) + fabs(q) + fabs(r)) != 0.0) { p /= x, q /= x, r /= x; }
                        }
                        if ((s = SIGN(sqrt(p * p + q * q + r * r), p)) != 0.0) {
                            if (k == m) {
                                if (l != m) a[k][k - 1] = -a[k][k - 1];
                            } else {
                                a[k][k - 1] = -s * x;
                            }
                            p += s;
                            x = p / s, y = q / s, z = r / s;
                            q /= p, r /= p;
                            for (int j = k; j <= nn; j++) {
                                p = a[k][j] + q * a[k + 1][j];
                                if (k != nn - 1) {
                                    p += r * a[k + 2][j];
                                    a[k + 2][j] -= p * z;
                                }
                                a[k + 1][j] -= p * y;
                                a[k][j] -= p * x;
                            }
                            int mmin = nn < k + 3 ? nn : k + 3;
                            for (int i = l; i <= mmin; i++) {
                                p = x * a[i][k] + y * a[i][k + 1];
                                if (k != nn - 1) {
                                    p += z * a[i][k + 2];
                                    a[i][k + 2] -= p * r;
                                }
                                a[i][k + 1] -= p * q;
                                a[i][k] -= p;
                            }
                        }
                    }
                }
            }
        } while (nn >= 1 && l < nn - 1);
    }
    vector<complex<double>> res;
    for (int i = 1; i <= n; i++) res.emplace_back(wr[i], wi[i]);
    sort(res.begin(), res.end(), [](const complex<double>& u, const complex<double>& v) {
        if (fabs(u.real() - v.real()) > 1e-9) return u.real() < v.real();
        return u.imag() < v.imag();
    });
    return res;
}
