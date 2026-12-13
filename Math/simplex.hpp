// 線形計画法 (単体法、2 段階): maximize c^T x subject to A x <= b, x >= 0
// solve() の戻り値: 0 = 最適解あり (value, x), 1 = 実行不可能, 2 = 非有界
// b に負の値があるときは人工変数 (列 n) で実行可能基底を作る (第 1 段階)。
// 入る変数は被約費用が最小のもの (同値なら番号が小さいもの)、出る変数は比の最小 (同値なら番号が小さいもの)。
// 計算量: 1 回のピボットが O(NM)、ピボット回数は最悪で指数的
struct Simplex {
    int m, n;
    vector<int> N, B;
    vector<vector<double>> D;
    double value = 0;
    vector<double> x;
    static constexpr double eps = 1e-9;

    Simplex(const vector<vector<double>>& A, const vector<double>& b, const vector<double>& c)
        : m(b.size()), n(c.size()), N(n + 1), B(m), D(m + 2, vector<double>(n + 2)) {
        for (int i = 0; i < m; i++)
            for (int j = 0; j < n; j++) D[i][j] = A[i][j];
        for (int i = 0; i < m; i++) { B[i] = n + i; D[i][n] = -1; D[i][n + 1] = b[i]; }
        for (int j = 0; j < n; j++) { N[j] = j; D[m][j] = -c[j]; }
        N[n] = -1;
        D[m + 1][n] = 1;
    }

    void pivot(int r, int s) {
        double inv = 1 / D[r][s];
        for (int i = 0; i < m + 2; i++) {
            if (i == r || fabs(D[i][s]) <= eps) continue;
            double inv2 = D[i][s] * inv;
            for (int j = 0; j < n + 2; j++) D[i][j] -= D[r][j] * inv2;
            D[i][s] = D[r][s] * inv2;
        }
        for (int j = 0; j < n + 2; j++) if (j != s) D[r][j] *= inv;
        for (int i = 0; i < m + 2; i++) if (i != r) D[i][s] *= -inv;
        D[r][s] = inv;
        swap(B[r], N[s]);
    }

    // phase 1: 目的関数の行 m, phase 2: 人工変数の行 m + 1。非有界なら false
    bool simplex(int phase) {
        int row = m + phase - 1;
        while (true) {
            int s = -1;
            for (int j = 0; j <= n; j++) {
                if (N[j] == -phase) continue;
                if (s == -1 || make_pair(D[row][j], N[j]) < make_pair(D[row][s], N[s])) s = j;
            }
            if (D[row][s] >= -eps) return true;
            int r = -1;
            for (int i = 0; i < m; i++) {
                if (D[i][s] <= eps) continue;
                if (r == -1 || make_pair(D[i][n + 1] / D[i][s], B[i]) < make_pair(D[r][n + 1] / D[r][s], B[r])) r = i;
            }
            if (r == -1) return false;
            pivot(r, s);
        }
    }

    int solve() {
        x.assign(n, 0);
        value = 0;
        int r = 0;
        for (int i = 1; i < m; i++) if (D[i][n + 1] < D[r][n + 1]) r = i;
        if (m > 0 && D[r][n + 1] < -eps) {
            pivot(r, n);
            if (!simplex(2) || D[m + 1][n + 1] < -eps) return 1;
            for (int i = 0; i < m; i++) {
                if (B[i] != -1) continue;
                int s = 0;
                for (int j = 1; j <= n; j++)
                    if (make_pair(D[i][j], N[j]) < make_pair(D[i][s], N[s])) s = j;
                pivot(i, s);
            }
        }
        if (!simplex(1)) return 2;
        for (int i = 0; i < m; i++) if (B[i] < n && B[i] >= 0) x[B[i]] = D[i][n + 1];
        value = D[m][n + 1];
        return 0;
    }
};
