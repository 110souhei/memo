// Jacobi eigenvalue decomposition（対称実行列の固有値分解）

using std::vector;
using std::pair;
using std::sort;

pair<vector<double>, vector<vector<double>>> jacobi_eigen(vector<vector<double>> a) {
    int n = a.size();
    // n = 0 の場合
    if (n == 0) return { {}, {} };
    // n = 1 の場合
    if (n == 1) return { { a[0][0] }, { {1.0} } };

    // 固有ベクトル初期値は単位行列
    vector<vector<double>> v(n, vector<double>(n));
    for (int i = 0; i < n; ++i) v[i][i] = 1.0;

    const double eps = 1e-24;
    const int max_sweeps = 100;

    for (int sweep = 0; sweep < max_sweeps; ++sweep) {
        // off-diagonal sum of squares
        double off_sum = 0.0;
        for (int p = 0; p < n; ++p) {
            for (int q = p + 1; q < n; ++q) {
                off_sum += a[p][q] * a[p][q];
            }
        }
        double frob_sq = 0.0;
        for (int i = 0; i < n; ++i) frob_sq += a[i][i] * a[i][i];
        frob_sq += off_sum;
        if (off_sum < eps * frob_sq) break;

        // cyclic sweep over all pairs (p, q)
        for (int p = 0; p < n - 1; ++p) {
            for (int q = p + 1; q < n; ++q) {
                double apq = a[p][q];
                if (apq == 0.0) continue;

                // compute rotation parameters
                double app = a[p][p];
                double aqq = a[q][q];
                double tau = (aqq - app) / (2.0 * apq);
                double t;
                if (tau >= 0.0) t = 1.0 / (tau + sqrt(1.0 + tau * tau));
                else t = -1.0 / (-tau + sqrt(1.0 + tau * tau));
                double c = 1.0 / sqrt(1.0 + t * t);
                double s = t * c;

                // update diagonal elements
                a[p][p] = c * c * app - 2.0 * c * s * apq + s * s * aqq;
                a[q][q] = s * s * app + 2.0 * c * s * apq + c * c * aqq;
                a[p][q] = a[q][p] = 0.0;

                // update off-diagonal elements
                for (int i = 0; i < n; ++i) {
                    if (i == p || i == q) continue;
                    double aip = a[i][p];
                    double aiq = a[i][q];
                    a[i][p] = aip * c - aiq * s;
                    a[p][i] = a[i][p];
                    a[i][q] = aiq * c + aip * s;
                    a[q][i] = a[i][q];
                }

                // update eigenvector matrix
                for (int i = 0; i < n; ++i) {
                    double vip = v[i][p];
                    double viq = v[i][q];
                    v[i][p] = vip * c - viq * s;
                    v[i][q] = viq * c + vip * s;
                }
            }
        }
    }

    // collect eigenvalues and eigenvectors
    vector<pair<double, vector<double>>> evs;
    evs.reserve(n);
    for (int i = 0; i < n; ++i) {
        vector<double> vec(n);
        for (int j = 0; j < n; ++j) vec[j] = v[j][i];
        evs.emplace_back(a[i][i], std::move(vec));
    }
    sort(evs.begin(), evs.end(),
         [](const pair<double, vector<double>>& a,
            const pair<double, vector<double>>& b) {
             return a.first < b.first;
         });

    vector<double> vals;
    vals.reserve(n);
    vector<vector<double>> vecs;
    vecs.reserve(n);
    for (const auto& p : evs) {
        vals.push_back(p.first);
        vecs.push_back(std::move(const_cast<vector<double>&>(p.second)));
    }
    return { vals, vecs };
}
