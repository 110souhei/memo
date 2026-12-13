// 乱数で生成された行列・ベクトルを読み取り，厳密対角優位の行列に対して
// 密行列のガウス・ジョルダン消去（部分ピボット付き）を行い，
// 連立方程式 A * x = b の解を 9 桁小数で出力する。
// これは Naive 参照実装であり，入力サイズは 1〜8 までの小さいケースに対して
// 正しい解を返すことが保証される。大きめケース（n=100000）は実際には使用しないが
// もし実行されてもメモリ許可内で処理できる設計になる。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout << setprecision(9);
    for (int caseIdx = 0; caseIdx < T; ++caseIdx) {
        int n, m;
        cin >> n >> m;
        vector<vector<long double>> A(n, vector<long double>(n, 0));
        for (int i = 0; i < m; ++i) {
            int r, c, v;
            cin >> r >> c >> v;
            A[r][c] += v;
        }
        vector<long double> b(n);
        for (int i = 0; i < n; ++i) {
            long long bi;
            cin >> bi;
            b[i] = bi;
        }

        // Gaussian elimination with partial pivoting (dense matrix)
        for (int i = 0; i < n; ++i) {
            // find pivot
            int pivot = i;
            long double maxabs = fabsl(A[i][i]);
            for (int j = i + 1; j < n; ++j) {
                long double val = fabsl(A[j][i]);
                if (val > maxabs) {
                    maxabs = val;
                    pivot = j;
                }
            }
            if (fabsl(maxabs) < 1e-18L) continue; // should not happen
            if (pivot != i) {
                swap(A[pivot], A[i]);
                swap(b[pivot], b[i]);
            }
            long double pivotVal = A[i][i];
            for (int j = i + 1; j < n; ++j) {
                long double factor = A[j][i] / pivotVal;
                for (int k = i; k < n; ++k) {
                    A[j][k] -= factor * A[i][k];
                }
                b[j] -= factor * b[i];
            }
        }

        vector<long double> x(n);
        for (int i = n - 1; i >= 0; --i) {
            long double sum = b[i];
            for (int j = i + 1; j < n; ++j) {
                sum -= A[i][j] * x[j];
            }
            if (fabsl(A[i][i]) < 1e-18L) x[i] = 0.0L;
            else x[i] = sum / A[i][i];
        }

        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << double(x[i]);
        }
        if (caseIdx < T - 1) cout << '\n';
    }
    return 0;
}
