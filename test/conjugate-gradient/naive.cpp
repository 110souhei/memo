// 直接的暴力法: 小規模行列を行基本変形で解く。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout << setprecision(9);
    for (int tc = 0; tc < T; ++tc) {
        int n;
        long long k;
        cin >> n >> k;
        vector<vector<double>> A(n, vector<double>(n, 0.0));
        for (long long idx = 0; idx < k; ++idx) {
            int i, j;
            double v;
            cin >> i >> j >> v;
            A[i][j] += v;               // duplicates are summed
        }
        vector<double> b(n, 0.0);
        for (int i = 0; i < n; ++i) cin >> b[i];

        if (n > 0) {
            // Gaussian elimination with partial pivoting
            for (int col = 0; col < n; ++col) {
                // find pivot
                int pivot = col;
                for (int row = col + 1; row < n; ++row)
                    if (fabs(A[row][col]) > fabs(A[pivot][col])) pivot = row;
                if (fabs(A[pivot][col]) < 1e-12) continue; // should not happen
                if (pivot != col) {
                    swap(A[pivot], A[col]);
                    swap(b[pivot], b[col]);
                }
                double div = A[col][col];
                for (int row = col + 1; row < n; ++row) {
                    double factor = A[row][col] / div;
                    for (int c = col; c < n; ++c)
                        A[row][c] -= factor * A[col][c];
                    b[row] -= factor * b[col];
                }
            }

            vector<double> x(n, 0.0);
            for (int i = n - 1; i >= 0; --i) {
                double sum = b[i];
                for (int j = i + 1; j < n; ++j) sum -= A[i][j] * x[j];
                x[i] = sum / A[i][i];
            }

            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << x[i];
            }
        }
        cout << '\n';
    }
    return 0;
}
