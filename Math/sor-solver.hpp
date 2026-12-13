// SOR と Jacobi 反復法を提供するヘルパー
// 仕様: sor, jacobi_iteration (vector<double>)

vector<double> sor(const vector<vector<double>>& A, const vector<double>& b,
                   double omega = 1.0, double tol = 1e-13, int max_iter = 100000) {
    int n = (int)A.size();
    if (n == 0) return vector<double>();
    vector<double> x(n, 0.0);
    for (int iter = 0; iter < max_iter; ++iter) {
        double max_diff = 0.0;
        for (int i = 0; i < n; ++i) {
            const vector<double>& Ai = A[i];
            double sigma = 0.0;
            for (int j = 0; j < i; ++j) sigma += Ai[j] * x[j];
            for (int j = i + 1; j < n; ++j) sigma += Ai[j] * x[j];
            double x_new_gauss = ((b[i] - sigma) / Ai[i]);
            double x_old = x[i];
            double x_updated = x_old + omega * (x_new_gauss - x_old);
            max_diff = max(max_diff, fabs(x_updated - x_old));
            x[i] = x_updated;
        }
        if (max_diff <= tol) break;
    }
    return x;
}

vector<double> jacobi_iteration(const vector<vector<double>>& A, const vector<double>& b,
                                double tol = 1e-13, int max_iter = 100000) {
    int n = (int)A.size();
    if (n == 0) return vector<double>();
    vector<double> x(n, 0.0);
    for (int iter = 0; iter < max_iter; ++iter) {
        vector<double> x_new(n);
        double max_diff = 0.0;
        for (int i = 0; i < n; ++i) {
            const vector<double>& Ai = A[i];
            double sigma = 0.0;
            for (int j = 0; j < n; ++j) if (j != i) sigma += Ai[j] * x[j];
            double x_val = (b[i] - sigma) / Ai[i];
            max_diff = max(max_diff, fabs(x_val - x[i]));
            x_new[i] = x_val;
        }
        x.swap(x_new);
        if (max_diff <= tol) break;
    }
    return x;
}
