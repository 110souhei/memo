// Conjugate Gradient アルゴリズムを用いた疎対称正定値行列の線形方程式解法
vector<double> conjugate_gradient(
    int n,
    const vector<tuple<int, int, double>>& entries,
    const vector<double>& b,
    double tol = 1e-12,
    int max_iter = 10000
) {
    if (n == 0) return {};

    // Prepare CSR format (row_ptr, col_idx, val)
    vector<vector<pair<int, double>>> rows(n);
    for (auto [i, j, v] : entries) {
        rows[i].push_back({j, v});
    }

    vector<int> row_ptr(n + 1, 0);
    vector<int> col_idx;
    vector<double> val;
    col_idx.reserve(entries.size());
    val.reserve(entries.size());

    for (int i = 0; i < n; ++i) {
        auto &vec = rows[i];
        sort(vec.begin(), vec.end(),
             [](const pair<int, double>& a, const pair<int, double>& b) {
                 return a.first < b.first;
             });
        int prev_j = -1;
        double acc = 0.0;
        for (auto [j, v] : vec) {
            if (j != prev_j) {
                if (prev_j != -1) {
                    col_idx.push_back(prev_j);
                    val.push_back(acc);
                }
                prev_j = j;
                acc = v;
            } else {
                acc += v;  // duplicate column
            }
        }
        if (prev_j != -1) {
            col_idx.push_back(prev_j);
            val.push_back(acc);
        }
        row_ptr[i + 1] = static_cast<int>(col_idx.size());
    }

    // Helper: matrix-vector product (CSR)
    auto mat_vec = [&](const vector<double>& vec, vector<double>& out) {
        out.assign(n, 0.0);
        for (int i = 0; i < n; ++i) {
            for (int idx = row_ptr[i]; idx < row_ptr[i + 1]; ++idx) {
                out[i] += val[idx] * vec[col_idx[idx]];
            }
        }
    };

    // dot product
    auto dot = [&](const vector<double>& x, const vector<double>& y) {
        double s = 0.0;
        for (int i = 0; i < n; ++i) s += x[i] * y[i];
        return s;
    };

    vector<double> x(n, 0.0);       // initial guess 0
    vector<double> r = b;           // r = b - A*x, x=0 => r=b
    vector<double> p = r;           // initial direction
    double rsold = dot(r, r);

    double b_norm = sqrt(dot(b, b));
    if (b_norm == 0.0) { // trivial case
        return x;
    }
    double resid = sqrt(rsold);
    if (resid <= tol * b_norm) return x;

    vector<double> Ap(n);
    for (int iter = 0; iter < max_iter && resid > tol * b_norm; ++iter) {
        mat_vec(p, Ap);               // Ap = A * p
        double alpha = rsold / dot(p, Ap);
        for (int i = 0; i < n; ++i) {
            x[i] += alpha * p[i];
            r[i] -= alpha * Ap[i];
        }
        double rsnew = dot(r, r);
        resid = sqrt(rsnew);
        if (resid <= tol * b_norm) break;
        double beta = rsnew / rsold;
        for (int i = 0; i < n; ++i) {
            p[i] = r[i] + beta * p[i];
        }
        rsold = rsnew;
    }

    return x;
}
