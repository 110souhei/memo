// 直感的に行列式と逆行列を求める、Cramer's rule とラプラス展開（全順列列挙）を用いた naïve 実装
// すべての演算は n <= 6 なので、n! の枚数で十分高速であることを前提に書かれた
// すべての入力は整数で与えられ、出力は必要な小数点以下 9 桁で行われる。

#include <bits/stdc++.h>
using namespace std;

// --------- 行列式を全順列で計算 ----------
long long det_permutation(const vector<vector<long long>>& m) {
    int n = (int)m.size();
    if (n == 0) return 1;          // 空行列の行列式は 1（ただし本プログラムでは使われない）
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    long long det = 0;
    do {
        // パーミュテーションの符号を巡回逆順数で判定
        int inv = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (perm[j] < perm[i]) ++inv;
        int sign = (inv % 2 == 0) ? 1 : -1;
        long long prod = 1;
        for (int i = 0; i < n; ++i)
            prod *= m[i][perm[i]];
        det += sign * prod;
    } while (next_permutation(perm.begin(), perm.end()));
    return det;
}

// --------- 行列 A の (delRow, delCol) を除いた余因子行列（行列式） ----------
long long det_minor(const vector<vector<long long>>& m, int delRow, int delCol) {
    int n = (int)m.size();
    vector<vector<long long>> sub(n - 1, vector<long long>(n - 1));
    int r = 0;
    for (int i = 0; i < n; ++i) if (i != delRow) {
        int c = 0;
        for (int j = 0; j < n; ++j) if (j != delCol) {
            sub[r][c] = m[i][j];
            ++c;
        }
        ++r;
    }
    return det_permutation(sub);
}

// --------- メイン ----------
int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    cout.setf(ios::fixed);
    cout << setprecision(9);

    for (int tc = 0; tc < T; ++tc) {
        int n;
        cin >> n;
        vector<vector<long long>> A(n, vector<long long>(n));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < n; ++j) {
                long long x;
                cin >> x;
                A[i][j] = x;
            }
        vector<long long> b(n);
        for (int i = 0; i < n; ++i) {
            long long x;
            cin >> x;
            b[i] = x;
        }

        long long det = det_permutation(A);
        int det_sign = (det > 0) ? 1 : (det < 0) ? -1 : 0;
        double log_abs_det = (det == 0) ? 0.0 : log((long double)llabs(det));

        // --------- 解ベクトル x (Cramer's rule) ----------
        vector<double> x(n);
        for (int col = 0; col < n; ++col) {
            vector<vector<long long>> Bm = A;
            for (int i = 0; i < n; ++i) Bm[i][col] = b[i];
            long long det_i = det_permutation(Bm);
            x[col] = (det == 0) ? 0.0 : double(det_i) / double(det);
        }

        // --------- 逆行列 ----------
        vector<vector<double>> inv(n, vector<double>(n));
        if (det != 0) {
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j) {
                    long long minor = det_minor(A, i, j);
                    int sign = (( (i + j) % 2 == 0) ? 1 : -1);
                    inv[j][i] = double(sign * minor) / double(det);  // adjugate transposed
                }
        } else {
            // singular: fill with zeros (not expected in test data)
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    inv[i][j] = 0.0;
        }

        // --------- 出力 ----------
        cout << det_sign << " " << log_abs_det << "\n";
        for (int i = 0; i < n; ++i) {
            if (i) cout << ' ';
            cout << x[i];
        }
        cout << "\n";
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (j) cout << ' ';
                cout << inv[i][j];
            }
            cout << "\n";
        }
    }
    return 0;
}
