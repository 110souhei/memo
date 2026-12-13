// すべての入力を行列とベクトルで直接扱い、Sylvester判定と
// クレマの規則で解く極めて単純な実装
#include <bits/stdc++.h>
using namespace std;

// 再帰的に行列の行列式を求める
double det(const vector<vector<double>>& M) {
    int n = (int)M.size();
    if (n == 0) return 1.0;
    if (n == 1) return M[0][0];
    double res = 0.0;
    for (int j = 0; j < n; ++j) {
        // minor matrix without row 0 and column j
        vector<vector<double>> sub(n-1, vector<double>(n-1));
        for (int r = 1; r < n; ++r) {
            int colIdx = 0;
            for (int c = 0; c < n; ++c) {
                if (c == j) continue;
                sub[r-1][colIdx++] = M[r][c];
            }
        }
        double sign = (j % 2 == 0) ? 1.0 : -1.0;
        res += sign * M[0][j] * det(sub);
    }
    return res;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n; cin >> n;
        vector<vector<double>> A(n, vector<double>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                long long v; cin >> v;
                A[i][j] = double(v);
            }
        vector<double> b(n);
        for (int i = 0; i < n; ++i) {
            long long v; cin >> v;
            b[i] = double(v);
        }

        bool ok = true;
        // Sylvester's criterion: leading principal minors must be > 0
        for (int k = 1; k <= n; ++k) {
            vector<vector<double>> sub(k, vector<double>(k));
            for (int r = 0; r < k; ++r)
                for (int c = 0; c < k; ++c)
                    sub[r][c] = A[r][c];
            double d = det(sub);
            if (d <= 1e-9) { ok = false; break; }
        }

        if (!ok) {
            cout << 0 << '\n';
            cout << "-inf\n";
            cout << fixed << setprecision(9);
            for (int i = 0; i < n; ++i) {
                if (i) cout << ' ';
                cout << 0.0;
            }
            cout << '\n';
            continue;
        }

        // all leading minors positive => matrix positive definite
        double detA = det(A);
        double log_det = log(detA); // equals 2*sum log Lii
        cout << 1 << '\n';
        cout << fixed << setprecision(9) << log_det << '\n';

        // Cramer's rule
        vector<double> x(n);
        for (int col = 0; col < n; ++col) {
            vector<vector<double>> M = A;
            for (int i = 0; i < n; ++i) M[i][col] = b[i];
            double detM = det(M);
            x[col] = detM / detA;
        }

        cout << fixed << setprecision(9);
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << x[i];
        }
        cout << '\n';
    }
    return 0;
}
