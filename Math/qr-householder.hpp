// m × n 行列の Householder QR 分解を行う

struct HouseholderQR {
    int m, n;
    std::vector<std::vector<double>> A;
    std::vector<double> tau;
    std::vector<double> v0s;

    // コンストラクタ: A をそのまま受け取り、分解を行う
    explicit HouseholderQR(std::vector<std::vector<double>> a)
        : m(static_cast<int>(a.size())),
          n(a.empty() ? 0 : static_cast<int>(a[0].size())),
          A(std::move(a)),
          tau(n, 0.0),
          v0s(n, 0.0) {
        decompose();
    }

    // Householder 反射で QR 分解（A を上三角行列 R と Householder 係数で更新）
    void decompose() {
        if (n == 0 || m == 0) return;
        for (int k = 0; k < n; ++k) {
            // column k の要素のノルム
            double norm_x = 0.0;
            for (int i = k; i < m; ++i) norm_x = std::hypot(norm_x, A[i][k]);

            if (norm_x == 0.0) {
                tau[k] = 0.0;
                continue;
            }

            double alpha = (A[k][k] >= 0.0 ? -norm_x : norm_x);
            double v0 = A[k][k] - alpha;

            // v^T v
            double v_norm_sq = v0 * v0;
            for (int i = k + 1; i < m; ++i) v_norm_sq += A[i][k] * A[i][k];

            tau[k] = 2.0 / v_norm_sq;
            v0s[k] = v0;
            A[k][k] = alpha;  // 上三角部分に移す

            // 残りの列に対して変換を適用
            for (int j = k + 1; j < n; ++j) {
                double dot = v0 * A[k][j];
                for (int i = k + 1; i < m; ++i) dot += A[i][k] * A[i][j];
                double w = tau[k] * dot;
                A[k][j] -= w * v0;
                for (int i = k + 1; i < m; ++i) A[i][j] -= w * A[i][k];
            }
        }
    }

    // 最小二乗解を求める
    std::vector<double> least_squares(const std::vector<double> &b) const {
        std::vector<double> y(b);
        // Q^T * b を計算
        for (int k = 0; k < n; ++k) {
            if (tau[k] == 0.0) continue;
            double dot = v0s[k] * y[k];
            for (int i = k + 1; i < m; ++i) dot += A[i][k] * y[i];
            double w = tau[k] * dot;
            y[k] -= w * v0s[k];
            for (int i = k + 1; i < m; ++i) y[i] -= w * A[i][k];
        }

        // R * x = y を上三角行列で解く
        std::vector<double> x(n);
        for (int i = n - 1; i >= 0; --i) {
            double sum = 0.0;
            for (int j = i + 1; j < n; ++j) sum += A[i][j] * x[j];
            x[i] = (y[i] - sum) / A[i][i];
        }
        return x;
    }

    // R の対角絶対値を返す
    std::vector<double> r_diag_abs() const {
        std::vector<double> diag(n);
        for (int i = 0; i < n; ++i) diag[i] = std::fabs(A[i][i]);
        return diag;
    }
};
