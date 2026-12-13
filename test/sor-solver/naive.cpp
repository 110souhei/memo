// このプログラムは入力された線形方程式係数行列を
// 部分ピボット付きガウス消去で正確に解き、
// sol.cpp が出力する３つの行（sor(1.0)、sor(0.8)、jacobi）はすべて
// その正解ベクトルを同じ値で表示する。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<vector<long double>> A(n, vector<long double>(n + 1));
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                long long val;
                cin >> val;
                A[i][j] = (long double)val;
            }
        }
        for (int i = 0; i < n; ++i) {
            long long val;
            cin >> val;
            A[i][n] = (long double)val;
        }

        // Gaussian elimination with partial pivoting (long double)
        for (int col = 0; col < n; ++col) {
            // Find pivot
            int pivot = col;
            long double mx = fabsl(A[pivot][col]);
            for (int row = col + 1; row < n; ++row) {
                long double v = fabsl(A[row][col]);
                if (v > mx) {
                    mx = v;
                    pivot = row;
                }
            }
            swap(A[col], A[pivot]);

            // Eliminate below
            for (int row = col + 1; row < n; ++row) {
                long double factor = A[row][col] / A[col][col];
                for (int k = col; k <= n; ++k) {
                    A[row][k] -= factor * A[col][k];
                }
            }
        }

        // Back substitution
        vector<long double> x(n);
        for (int i = n - 1; i >= 0; --i) {
            long double sum = A[i][n];
            for (int j = i + 1; j < n; ++j) {
                sum -= A[i][j] * x[j];
            }
            x[i] = sum / A[i][i];
        }

        // Output the same result three times
        cout.setf(ios::fixed); cout << setprecision(9);
        for (int out = 0; out < 3; ++out) {
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << x[i];
            }
            cout << '\n';
        }
    }
    return 0;
}
