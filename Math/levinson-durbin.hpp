// Math/levinson-durbin.hpp
using std::vector;

inline vector<double> levinson_durbin(const vector<double>& r, int p, double* err = nullptr) {
    if (p <= 0) {                      // no coefficients
        if (err) *err = r[0];
        return {};
    }
    vector<double> a(p, 0.0);           // a[0..p-1] = a_1..a_p
    double sigma = r[0];                // prediction error

    for (int k = 0; k < p; ++k) {
        // Compute reflection coefficient λ_k (correct sign)
        double sum = 0.0;
        for (int i = 0; i < k; ++i) {
            sum += a[i] * r[k - i];
        }
        double lambda = (r[k + 1] - sum) / sigma;   // sign corrected

        // Update coefficients a[0..k]
        vector<double> a_new(k + 1);
        for (int i = 0; i < k; ++i) {
            a_new[i] = a[i] + lambda * a[k - 1 - i];
        }
        a_new[k] = lambda;
        a.swap(a_new);

        // Update prediction error
        sigma *= (1.0 - lambda * lambda);
    }

    if (err) *err = sigma;
    return a;
}

// 対称正定値テプリッツ行列 T[i][j] = r[|i - j|] の連立方程式 T x = y を Levinson の漸化式で O(N^2) で解く
// f は T_k f = e_0 を満たす前向きベクトル (対称なので後ろ向きベクトルはその反転)
inline vector<double> toeplitz_solve(const vector<double>& r, const vector<double>& y) {
    int n = y.size();
    if (n == 0) return {};
    vector<long double> f(1, 1.0L / r[0]), x(1, (long double)y[0] / r[0]);
    for (int k = 1; k < n; ++k) {
        long double ef = 0, ex = 0;
        for (int i = 0; i < k; ++i) {
            ef += (long double)r[k - i] * f[i];
            ex += (long double)r[k - i] * x[i];
        }
        long double den = 1 - ef * ef;
        vector<long double> nf(k + 1);
        for (int i = 0; i <= k; ++i) {
            long double a = i < k ? f[i] : 0, b = i > 0 ? f[k - i] : 0;
            nf[i] = (a - ef * b) / den;
        }
        f.swap(nf);
        x.push_back(0);
        long double c = (long double)y[k] - ex;
        for (int i = 0; i <= k; ++i) x[i] += c * f[k - i];
    }
    return vector<double>(x.begin(), x.end());
}
