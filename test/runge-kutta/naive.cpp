// 絶対解を行列指数演算で計算し、同じ結果を２行出力する単純暴力実装
#include <bits/stdc++.h>
using namespace std;

using Mat = vector<vector<long double>>;

Mat matMul(const Mat& A, const Mat& B) {
    int n = A.size();
    Mat C(n, vector<long double>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int k = 0; k < n; ++k)
            for (int j = 0; j < n; ++j)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

Mat matAdd(const Mat& A, const Mat& B) {
    int n = A.size();
    Mat C(n, vector<long double>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            C[i][j] = A[i][j] + B[i][j];
    return C;
}

Mat matScale(const Mat& A, long double s) {
    int n = A.size();
    Mat B(n, vector<long double>(n, 0));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            B[i][j] = A[i][j] * s;
    return B;
}

long double matMaxAbs(const Mat& A) {
    long double mx = 0;
    for (auto& row : A)
        for (auto v : row) mx = max(mx, fabsl(v));
    return mx;
}

Mat matIdentity(int n) {
    Mat I(n, vector<long double>(n, 0));
    for (int i = 0; i < n; ++i) I[i][i] = 1;
    return I;
}

Mat matExp(const Mat& A, const vector<long double>& fac) {
    int n = A.size();
    // Scale A so that its max element ≤ 1
    Mat B = A;
    int m = 0;
    while (matMaxAbs(B) > 1.0L) {
        B = matScale(B, 0.5L);
        ++m;
    }
    // Taylor series up to 30 terms
    Mat result = matIdentity(n);
    Mat term = matIdentity(n);
    for (int k = 1; k < 30; ++k) {
        term = matMul(term, B);
        Mat addterm = matScale(term, 1.0L / fac[k]);
        result = matAdd(result, addterm);
    }
    // Squaring m times to undo scaling
    while (m--) result = matMul(result, result);
    return result;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    // Precompute factorials up to 30 (as long double)
    vector<long double> fac(31, 1.0L);
    for (int i = 1; i <= 30; ++i) fac[i] = fac[i - 1] * i;

    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        Mat M(n, vector<long double>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                int v; cin >> v;
                M[i][j] = v;
            }
        vector<long double> y0(n);
        for (int i = 0; i < n; ++i) {
            int v; cin >> v;
            y0[i] = v;
        }
        long double t1; cin >> t1;

        // Build matrix A = t1 * M
        Mat A(n, vector<long double>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                A[i][j] = M[i][j] * t1;

        Mat expM = matExp(A, fac);
        vector<long double> y(n, 0);
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                y[i] += expM[i][j] * y0[j];

        // Output twice
        for (int rep = 0; rep < 2; ++rep) {
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << fixed << setprecision(9) << y[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
