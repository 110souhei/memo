// 1 つの行列から重み付き実数対称行列の固有値を、
/// 3000 回の未シフト QR 反復で求める単純なブルートフォース実装

#include <bits/stdc++.h>
using namespace std;
using ld = double;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<ld>> A(n, vector<ld>(n, 0.0));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j)
                cin >> A[i][j];

        if (n > 0) {
            const int ITER = 3000;
            for (int it = 0; it < ITER; ++it) {
                // QR 分解 (Gram-Schmidt)
                vector<vector<ld>> Q(n, vector<ld>(n, 0.0));
                vector<vector<ld>> R(n, vector<ld>(n, 0.0));
                for (int i = 0; i < n; ++i) {
                    vector<ld> v(n);
                    for (int r = 0; r < n; ++r) v[r] = A[r][i];
                    for (int j = 0; j < i; ++j) {
                        ld dot = 0.0;
                        for (int r = 0; r < n; ++r) dot += Q[r][j] * v[r];
                        R[j][i] = dot;
                        for (int r = 0; r < n; ++r) v[r] -= dot * Q[r][j];
                    }
                    ld norm = 0.0;
                    for (int r = 0; r < n; ++r) norm += v[r] * v[r];
                    norm = sqrt(norm);
                    R[i][i] = norm;
                    if (norm > 0) {
                        for (int r = 0; r < n; ++r) Q[r][i] = v[r] / norm;
                    } else {
                        for (int r = 0; r < n; ++r) Q[r][i] = 0.0;
                    }
                }
                // A = R * Q
                vector<vector<ld>> B(n, vector<ld>(n, 0.0));
                for (int r = 0; r < n; ++r)
                    for (int c = 0; c < n; ++c) {
                        ld sum = 0.0;
                        for (int k = 0; k < n; ++k) sum += R[r][k] * Q[k][c];
                        B[r][c] = sum;
                    }
                A.swap(B);
            }
            // 近似対角要素が固有値
            vector<ld> vals(n);
            for (int i = 0; i < n; ++i) vals[i] = A[i][i];
            sort(vals.begin(), vals.end());
            cout.setf(ios::fixed);
            cout << setprecision(9);
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << vals[i];
            }
        }
        cout << "\n1\n";
    }
    return 0;
}
