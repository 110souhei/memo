// ブラウザによるシンプルなBrute Force実装：ToeplitzソルバーとAR係数計算

#include <bits/stdc++.h>
using namespace std;

// Gaussian elimination for dense matrix A (n x n) and right-hand side b (n).
// Uses long double for higher precision. The system is assumed to be non-singular.
vector<long double> gauss(long double A[][5001], long double b[], int n) {
    // Augmented matrix M[i][j] for j=0..n (last column is b)
    static long double M[5001][5002];
    for (int i = 0; i < n; ++i) {
        for (int j = 0; j < n; ++j) M[i][j] = A[i][j];
        M[i][n] = b[i];
    }

    // Forward elimination
    for (int i = 0; i < n; ++i) {
        int piv = i;
        for (int k = i + 1; k < n; ++k) {
            if (fabsl(M[k][i]) > fabsl(M[piv][i])) piv = k;
        }
        // swap rows if needed
        if (piv != i) {
            for (int j = i; j <= n; ++j) swap(M[i][j], M[piv][j]);
        }
        long double div = M[i][i];
        // normalize row
        for (int j = i; j <= n; ++j) M[i][j] /= div;
        // eliminate below
        for (int k = i + 1; k < n; ++k) {
            long double factor = M[k][i];
            for (int j = i; j <= n; ++j) M[k][j] -= factor * M[i][j];
        }
    }
    // Back substitution
    vector<long double> x(n);
    for (int i = n - 1; i >= 0; --i) {
        long double sum = M[i][n];
        for (int j = i + 1; j < n; ++j) sum -= M[i][j] * x[j];
        x[i] = sum;  // because M[i][i] == 1 after normalization
    }
    return x;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<long long> r(N);
        for (int i = 0; i < N; ++i) cin >> r[i];
        vector<int> y(N);
        for (int i = 0; i < N; ++i) cin >> y[i];
        int p = -1;
        if (N > 1) cin >> p;

        // Build Toeplitz matrix T[i][j] = r[abs(i-j)]
        static long double Tmat[5001][5001];
        static long double rhs[5001];
        for (int i = 0; i < N; ++i) {
            rhs[i] = y[i];
            for (int j = 0; j < N; ++j) {
                Tmat[i][j] = (long double)r[abs(i - j)];
            }
        }
        vector<long double> x = gauss(Tmat, rhs, N);

        // Output x
        for (int i = 0; i < N; ++i) {
            if (i) cout << ' ';
            cout << fixed << setprecision(9) << (double)x[i];
        }
        cout << '\n';

        if (N > 1) {
            // Build AR coefficient matrix R[i][j] = r[abs(i-j)], i,j=0..p-1
            static long double Rmat[5001][5001];
            static long double rhsA[5001];
            for (int i = 0; i < p; ++i) {
                rhsA[i] = (long double)r[i + 1];
                for (int j = 0; j < p; ++j) {
                    Rmat[i][j] = (long double)r[abs(i - j)];
                }
            }
            vector<long double> a = gauss(Rmat, rhsA, p);

            // Compute prediction error
            long double err = (long double)r[0];
            for (int j = 0; j < p; ++j) {
                err -= a[j] * (long double)r[j + 1];
            }

            // Output a_1 .. a_p and err
            for (int j = 0; j < p; ++j) {
                if (j) cout << ' ';
                cout << fixed << setprecision(9) << (double)a[j];
            }
            cout << ' ' << fixed << setprecision(9) << (double)err << '\n';
        }
    }
    return 0;
}
