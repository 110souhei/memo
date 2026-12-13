// パワーイテレーションとインバースイテレーションの実装

using std::vector;
using std::pair;
using std::fabs;
using std::sqrt;
using std::swap;
using std::min;
using std::max;

// ベクトルと行列のドット積・ノルム
inline double dot(const vector<double>& a, const vector<double>& b) {
    double s = 0.0;
    for (size_t i = 0; i < a.size(); ++i) s += a[i] * b[i];
    return s;
}
inline double norm(const vector<double>& a) {
    return sqrt(dot(a, a));
}
inline vector<double> mat_vec_mul(const vector<vector<double>>& A, const vector<double>& x) {
    size_t n = A.size();
    vector<double> y(n, 0.0);
    for (size_t i = 0; i < n; ++i) {
        double s = 0.0;
        const auto& Ai = A[i];
        for (size_t j = 0; j < n; ++j) s += Ai[j] * x[j];
        y[i] = s;
    }
    return y;
}
// 最小（または最大）絶対値成分のインデックス
inline int sign_index(const vector<double>& v) {
    int idx = 0;
    double best = fabs(v[0]);
    for (size_t i = 1; i < v.size(); ++i) {
        double val = fabs(v[i]);
        if (val > best) {
            best = val;
            idx = (int)i;
        }
    }
    return idx;
}
// 最小絶対値成分が負なら符号反転
inline void adjust_sign(vector<double>& v) {
    int idx = sign_index(v);
    if (v[idx] < 0.0) {
        for (auto& x : v) x = -x;
    }
}

// パワーイテレーション
inline pair<double, vector<double>> power_iteration(const vector<vector<double>>& A,
                                                    double tol = 1e-14,
                                                    int max_iter = 1000000) {
    size_t n = A.size();
    if (n == 0) return {0.0, {}};
    if (n == 1) {
        double lambda = A[0][0];
        vector<double> vec(1, 1.0);
        return {lambda, vec};
    }
    // 初期ベクトル (1,2,...,n) を単位ベクトルに正規化
    vector<double> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = static_cast<double>(i + 1);
    double vnorm = norm(v);
    for (double& x : v) x /= vnorm;

    vector<double> w(n);
    for (int iter = 0; iter < max_iter; ++iter) {
        // w = A * v
        for (size_t i = 0; i < n; ++i) {
            double s = 0.0;
            const auto& Ai = A[i];
            for (size_t j = 0; j < n; ++j) s += Ai[j] * v[j];
            w[i] = s;
        }
        // 正規化
        double wnorm = norm(w);
        for (double& x : w) x /= wnorm;
        // 変更量計算
        double diff = 0.0;
        for (size_t i = 0; i < n; ++i) {
            double d = w[i] - v[i];
            diff += d * d;
        }
        diff = sqrt(diff);
        v.swap(w);
        if (diff < tol) break;
    }

    // Rayleigh quotient
    vector<double> Aw = mat_vec_mul(A, v);
    double lambda = dot(v, Aw);

    // 符号調整
    adjust_sign(v);

    return {lambda, v};
}

// LU分解（部分ピボット）と解法
namespace {
bool lu_decompose(const vector<vector<double>>& B, vector<vector<double>>& LU,
                  vector<int>& piv, double pivot_tol = 1e-12) {
    size_t n = B.size();
    LU = B;
    piv.resize(n);
    for (size_t i = 0; i < n; ++i) piv[i] = (int)i;
    for (size_t k = 0; k < n; ++k) {
        // ピボット探索
        int piv_row = (int)k;
        double max_val = fabs(LU[k][k]);
        for (size_t i = k + 1; i < n; ++i) {
            double val = fabs(LU[i][k]);
            if (val > max_val) {
                max_val = val;
                piv_row = (int)i;
            }
        }
        if (max_val < pivot_tol) return false; // singular
        if (piv_row != (int)k) {
            swap(LU[k], LU[piv_row]);
            swap(piv[k], piv[piv_row]);
        }
        double pivot = LU[k][k];
        for (size_t i = k + 1; i < n; ++i) {
            double factor = LU[i][k] / pivot;
            LU[i][k] = factor;
            for (size_t j = k + 1; j < n; ++j) {
                LU[i][j] -= factor * LU[k][j];
            }
        }
    }
    return true;
}
vector<double> lu_solve(const vector<vector<double>>& LU,
                        const vector<int>& piv,
                        const vector<double>& b) {
    size_t n = b.size();
    vector<double> x(n);
    // ピボット適用
    for (size_t i = 0; i < n; ++i) x[i] = b[piv[i]];
    // 前向き代入
    for (size_t i = 0; i < n; ++i) {
        double sum = x[i];
        for (size_t j = 0; j < i; ++j) sum -= LU[i][j] * x[j];
        // L diagonal is 1, no division
        x[i] = sum;
    }
    // 後ろ向き代入
    for (int i = (int)n - 1; i >= 0; --i) {
        double sum = x[i];
        for (size_t j = i + 1; j < n; ++j) sum -= LU[i][j] * x[j];
        x[i] = sum / LU[i][i];
    }
    return x;
}
} // unnamed namespace

// 逆イテレーション
inline pair<double, vector<double>> inverse_iteration(const vector<vector<double>>& A,
                                                     double mu,
                                                     double tol = 1e-14,
                                                     int max_iter = 10000) {
    size_t n = A.size();
    if (n == 0) return {0.0, {}};
    if (n == 1) {
        // For a 1×1 matrix the eigenpair is immediately known.
        // Handle the (almost) singular case by perturbing mu if necessary
        double denom = A[0][0] - mu;
        if (fabs(denom) < 1e-12) denom += 1e-10;
        // Initial vector is (1)
        vector<double> v(1, 1.0);
        // Rayleigh quotient gives the true eigenvalue
        double lambda = A[0][0];
        adjust_sign(v);
        return {lambda, v};
    }
    // B = A - mu I
    auto B = A;
    for (size_t i = 0; i < n; ++i) B[i][i] -= mu;
    vector<vector<double>> LU;
    vector<int> piv;
    if (!lu_decompose(B, LU, piv)) {
        // singular, perturb mu
        mu += 1e-10;
        B = A;
        for (size_t i = 0; i < n; ++i) B[i][i] -= mu;
        lu_decompose(B, LU, piv); // assume solvable now
    }

    // 初期ベクトル (1,2,...,n) を単位ベクトルに正規化
    vector<double> v(n);
    for (size_t i = 0; i < n; ++i) v[i] = static_cast<double>(i + 1);
    double vnorm = norm(v);
    for (double& x : v) x /= vnorm;

    for (int iter = 0; iter < max_iter; ++iter) {
        // y = solve(B, v)
        vector<double> y = lu_solve(LU, piv, v);
        double ynorm = norm(y);
        if (ynorm == 0.0) ynorm = 1.0;
        for (double& x : y) x /= ynorm;
        // 差分ノルム
        double diff = 0.0;
        for (size_t i = 0; i < n; ++i) {
            double d = y[i] - v[i];
            diff += d * d;
        }
        diff = sqrt(diff);
        v.swap(y);
        if (diff < tol) break;
    }

    // Rayleigh quotient with A
    vector<double> Aw = mat_vec_mul(A, v);
    double lambda = dot(v, Aw);

    // 符号調整
    adjust_sign(v);
    return {lambda, v};
}
