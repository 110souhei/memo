// BiCGSTAB による疎非対称行列の線形方程式解法（CSR 表現）

struct SparseMatrix {
    int n;
    std::vector<int> start;   // 長さ n+1, start[i] ~ start[i+1]-1 が i 行の要素索引
    std::vector<int> col;     // 列番号
    std::vector<double> val;  // 値

    SparseMatrix() = default;
    SparseMatrix(int _n, std::vector<int> _start, std::vector<int> _col, std::vector<double> _val)
        : n(_n), start(std::move(_start)), col(std::move(_col)), val(std::move(_val)) {}

    std::vector<double> operator*(const std::vector<double>& x) const {
        std::vector<double> y(n, 0.0);
        for (int i = 0; i < n; ++i)
            for (int idx = start[i]; idx < start[i + 1]; ++idx)
                y[i] += val[idx] * x[col[idx]];
        return y;
    }

    void mul(const std::vector<double>& x, std::vector<double>& out) const {
        out.assign(n, 0.0);
        for (int i = 0; i < n; ++i)
            for (int idx = start[i]; idx < start[i + 1]; ++idx)
                out[i] += val[idx] * x[col[idx]];
    }

    static SparseMatrix from_triplets(int _n, const std::vector<std::tuple<int,int,double>>& t) {
        std::vector<std::vector<std::pair<int,double>>> rows(_n);
        for (auto [r,c,v] : t) rows[r].push_back({c, v});

        std::vector<int> start(_n + 1, 0);
        std::vector<int> col;
        std::vector<double> val;
        col.reserve(t.size());
        val.reserve(t.size());

        for (int i = 0; i < _n; ++i) {
            auto& row = rows[i];
            if (row.empty()) continue;
            std::sort(row.begin(), row.end(), [](auto &a, auto &b){ return a.first < b.first; });

            int last_col = -1;
            double sum = 0.0;
            for (auto &p : row) {
                if (p.first == last_col) {
                    sum += p.second;
                } else {
                    if (last_col != -1) {
                        col.push_back(last_col);
                        val.push_back(sum);
                    }
                    last_col = p.first;
                    sum = p.second;
                }
            }
            if (last_col != -1) {
                col.push_back(last_col);
                val.push_back(sum);
            }
            start[i + 1] = static_cast<int>(col.size());
        }
        return SparseMatrix(_n, std::move(start), std::move(col), std::move(val));
    }
};

static inline double dot_product(const std::vector<double>& a, const std::vector<double>& b) {
    double res = 0.0;
    int n = static_cast<int>(a.size());
    for (int i = 0; i < n; ++i)
        res += a[i] * b[i];
    return res;
}

static inline double norm2(const std::vector<double>& a) {
    return std::sqrt(dot_product(a, a));
}

// BiCGSTAB で Ax = b を解く
static inline std::vector<double> bicgstab(const SparseMatrix& A, const std::vector<double>& b,
                                          double tol = 1e-13, int max_iter = 100000) {
    int n = A.n;
    std::vector<double> x(n, 0.0);
    std::vector<double> r(n), rhat(n), p(n), v(n), s(n), t(n);
    double normb = norm2(b);
    if (normb == 0.0) return x;                // b == 0 なら 0 解

    r = b;                         // 初期残差 r = b - A*0
    rhat = r;

    double rho_old = 1.0, rho_new = 1.0;
    double alpha = 1.0, omega = 1.0;
    int iter = 0;

    while (iter < max_iter) {
        ++iter;
        rho_new = dot_product(rhat, r);
        if (std::abs(rho_new) < 1e-15) { // restart
            rho_new = 1.0;
            rhat = r;
            std::fill(p.begin(), p.end(), 0.0);
            std::fill(v.begin(), v.end(), 0.0);
            alpha = 1.0;
            omega = 1.0;
            rho_old = 1.0;
            continue;
        }

        double beta = (rho_new / rho_old) * (alpha / omega);
        for (int i = 0; i < n; ++i)
            p[i] = r[i] + beta * (p[i] - omega * v[i]);

        A.mul(p, v);
        double denom = dot_product(rhat, v);
        if (std::abs(denom) < 1e-20) {          // 異常値に対処
            alpha = 0.0;                       // 進化を止める
            continue;
        }
        alpha = rho_new / denom;

        for (int i = 0; i < n; ++i)
            s[i] = r[i] - alpha * v[i];

        double norm_s = norm2(s);
        if (norm_s <= tol * normb) { // 収束判定
            for (int i = 0; i < n; ++i)
                x[i] += alpha * p[i];
            break;
        }

        A.mul(s, t);
        double dot_ts = dot_product(t, s);
        double dot_tt = dot_product(t, t);
        double omega_new;
        if (std::abs(dot_tt) < 1e-20) {
            omega_new = 1.0;              // 推定値に固定して進める
        } else {
            omega_new = dot_ts / dot_tt;
        }
        omega = omega_new;

        for (int i = 0; i < n; ++i)
            x[i] += alpha * p[i] + omega * s[i];

        for (int i = 0; i < n; ++i)
            r[i] = s[i] - omega * t[i];

        if (norm2(r) <= tol * normb) break;   // 収束判定
        rho_old = rho_new;
    }
    return x;
}
