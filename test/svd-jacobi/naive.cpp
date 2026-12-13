// 1次元ジャコビを用いない単純な数値手法で奇異値を求める

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    for (int tc = 0; tc < T; ++tc) {
        int m, n;
        cin >> m >> n;
        vector<vector<double>> A(m, vector<double>(n));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < n; ++j)
                cin >> A[i][j];

        // B = A^T * A
        vector<vector<double>> B(n, vector<double>(n, 0.0));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                double s = 0.0;
                for (int k = 0; k < m; ++k) s += A[k][i] * A[k][j];
                B[i][j] = s;
            }

        const double eps = 1e-13;
        const int maxIter = 20000;

        for (int iter = 0; iter < maxIter; ++iter) {
            // Gram–Schmidt QR
            vector<vector<double>> Q(n, vector<double>(n, 0.0));
            vector<vector<double>> R(n, vector<double>(n, 0.0));
            for (int col = 0; col < n; ++col) {
                vector<double> v(n);
                for (int row = 0; row < n; ++row) v[row] = B[row][col];
                for (int k = 0; k < col; ++k) {
                    double dot = 0.0;
                    for (int row = 0; row < n; ++row) dot += Q[row][k] * v[row];
                    R[k][col] = dot;
                    for (int row = 0; row < n; ++row) v[row] -= dot * Q[row][k];
                }
                double norm = 0.0;
                for (int row = 0; row < n; ++row) norm += v[row] * v[row];
                norm = sqrt(norm);
                R[col][col] = norm;
                if (norm > 1e-12) {
                    for (int row = 0; row < n; ++row) Q[row][col] = v[row] / norm;
                }
            }

            // B_next = R * Q
            vector<vector<double>> B_next(n, vector<double>(n, 0.0));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    double sum = 0.0;
                    for (int k = 0; k < n; ++k) sum += R[i][k] * Q[k][j];
                    B_next[i][j] = sum;
                }

            // Check convergence
            double off = 0.0;
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    if (i != j) off += fabsl(B_next[i][j]);
            B.swap(B_next);
            if (off <= eps) break;
        }

        vector<double> eig(n);
        for (int i = 0; i < n; ++i) eig[i] = B[i][i];
        for (int i = 0; i < n; ++i)
            if (eig[i] < 0 && eig[i] > -1e-12) eig[i] = 0.0;

        vector<double> sigma(n);
        for (int i = 0; i < n; ++i) sigma[i] = sqrt(eig[i]);
        sort(sigma.begin(), sigma.end(), greater<double>());

        cout << setprecision(9);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << sigma[i];
        }
        cout << "\n1\n";
    }
    return 0;
}
