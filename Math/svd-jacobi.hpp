// 一辺Jacobi(ヘステンズ)による特異値分解

struct SVD {
    vector<vector<double>> U; // m x n, orthonormal columns
    vector<vector<double>> V; // n x n, orthogonal
    vector<double> S;         // singular values in descending order
};

SVD svd(const vector<vector<double>>& a) {
    int m = (int)a.size();
    int n = m ? (int)a[0].size() : 0;
    if (n == 0) {
        return SVD{{a, {}}, {}, {}};
    }

    SVD out;
    out.U = a;
    out.V.assign(n, vector<double>(n, 0.0));
    for (int i = 0; i < n; ++i) out.V[i][i] = 1.0;

    const double eps = 1e-15;

    for (int sweep = 0; sweep < 100; ++sweep) {
        bool skipped_all = true;
        for (int i = 0; i < n; ++i) {
            for (int j = i + 1; j < n; ++j) {
                double alpha = 0.0, beta = 0.0, gamma = 0.0;
                for (int k = 0; k < m; ++k) {
                    double ui = out.U[k][i];
                    double uj = out.U[k][j];
                    alpha += ui * ui;
                    beta  += uj * uj;
                    gamma += ui * uj;
                }
                double max_norm = sqrt(alpha * beta);
                if (fabs(gamma) <= eps * max_norm) continue;
                skipped_all = false;

                double zeta = (beta - alpha) / (2.0 * gamma);
                double absZ = fabs(zeta);
                double denom = absZ + sqrt(1.0 + zeta * zeta);
                double t = (zeta >= 0.0 ? 1.0 : -1.0) / denom;
                double c = 1.0 / sqrt(1.0 + t * t);
                double s = c * t;

                for (int k = 0; k < m; ++k) {
                    double ui = out.U[k][i];
                    double uj = out.U[k][j];
                    out.U[k][i] = c * ui - s * uj;
                    out.U[k][j] = s * ui + c * uj;
                }
                for (int r = 0; r < n; ++r) {
                    double vi = out.V[r][i];
                    double vj = out.V[r][j];
                    out.V[r][i] = c * vi - s * vj;
                    out.V[r][j] = s * vi + c * vj;
                }
            }
        }
        if (skipped_all) break;
    }

    vector<double> sigma(n);
    for (int i = 0; i < n; ++i) {
        double sum = 0.0;
        for (int k = 0; k < m; ++k) sum += out.U[k][i] * out.U[k][i];
        sigma[i] = sqrt(sum);
        if (sigma[i] > 1e-300) {
            double inv = 1.0 / sigma[i];
            for (int k = 0; k < m; ++k) out.U[k][i] *= inv;
        }
    }

    vector<int> order(n);
    iota(order.begin(), order.end(), 0);
    sort(order.begin(), order.end(),
         [&](int a, int b) { return sigma[a] > sigma[b]; });

    out.S.resize(n);
    vector<vector<double>> newU(m, vector<double>(n));
    vector<vector<double>> newV(n, vector<double>(n));
    for (int idx_new = 0; idx_new < n; ++idx_new) {
        int idx_old = order[idx_new];
        out.S[idx_new] = sigma[idx_old];
        for (int r = 0; r < m; ++r) newU[r][idx_new] = out.U[r][idx_old];
        for (int r = 0; r < n; ++r) newV[r][idx_new] = out.V[r][idx_old];
    }
    out.U.swap(newU);
    out.V.swap(newV);
    return out;
}
