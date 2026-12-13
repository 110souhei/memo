// Natural cubic spline である 2 つの点からなる線形補間も含む実装
struct CubicSpline {
    vector<double> x, y, m; // second derivatives

    CubicSpline(const vector<double>& x_in, const vector<double>& y_in)
        : x(x_in), y(y_in) {
        int n = x.size();
        m.assign(n, 0.0);
        if (n <= 2) return;                    // 二点なら m は全て0
        int k = n - 2;                        // 内部点の数
        vector<double> lower(k), diag(k), upper(k), rhs(k);
        for (int i = 0; i < k; ++i) {
            double h_prev = x[i + 1] - x[i];
            double h_next = x[i + 2] - x[i + 1];
            lower[i] = h_prev;                 // i==0 は使われない
            diag[i] = 2.0 * (h_prev + h_next);
            upper[i] = h_next;                 // i==k-1 は使われない
            rhs[i] = 6.0 * ((y[i + 2] - y[i + 1]) / h_next
                            - (y[i + 1] - y[i]) / h_prev);
        }
        lower[0] = 0.0;
        upper[k - 1] = 0.0;

        // 前進消去
        for (int i = 1; i < k; ++i) {
            double w = lower[i] / diag[i - 1];
            diag[i] -= w * upper[i - 1];
            rhs[i] -= w * rhs[i - 1];
        }
        // 後退代入
        vector<double> tmp(k);
        tmp[k - 1] = rhs[k - 1] / diag[k - 1];
        for (int i = k - 2; i >= 0; --i) {
            tmp[i] = (rhs[i] - upper[i] * tmp[i + 1]) / diag[i];
        }
        for (int i = 0; i < k; ++i) {
            m[i + 1] = tmp[i];
        }
    }

    // 位置 t での値を返す
    double operator()(double t) const {
        int n = x.size();
        int i = upper_bound(x.begin(), x.end(), t) - x.begin() - 1;
        i = max(0, i);
        i = min(i, n - 2);
        double h = x[i + 1] - x[i];
        double s = (t - x[i]) / h;          // 0 <= s <= 1 ただし t が区間外でも
        double h2 = h * h;
        double a = h2 * m[i] / 6.0;
        double b = h2 * m[i + 1] / 6.0;
        double c = y[i] - m[i] * h2 / 6.0;
        double d = y[i + 1] - m[i + 1] * h2 / 6.0;
        return a * (1 - s) * (1 - s) * (1 - s)
             + b * s * s * s
             + c * (1 - s)
             + d * s;
    }

    // 位置 t での一次導関数を返す
    double derivative(double t) const {
        int n = x.size();
        int i = upper_bound(x.begin(), x.end(), t) - x.begin() - 1;
        i = max(0, i);
        i = min(i, n - 2);
        double h = x[i + 1] - x[i];
        double s = (t - x[i]) / h;
        double h2 = h * h;
        double a = h2 * m[i] / 6.0;
        double b = h2 * m[i + 1] / 6.0;
        double c = y[i] - m[i] * h2 / 6.0;
        double d = y[i + 1] - m[i + 1] * h2 / 6.0;
        double num = -(h2 / 2.0) * m[i] * (1 - s) * (1 - s)
                   + (h2 / 2.0) * m[i + 1] * s * s
                   - c + d;
        return num / h;
    }
};
