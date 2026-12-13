// ラッパ: Bareiss fraction‑free eliminationで行列式と階数を求める
// `long long bareiss_det(vector<vector<long long>> a)`  : n×n 行列式 (空行列は1)
// `int bareiss_rank(vector<vector<long long>> a)`      : n×m 行列の階数

// 行列式
long long bareiss_det(vector<vector<long long>> a) {
    int n = a.size();
    if (n == 0) return 1;          // 空行列は 1
    if (n == 1) return a[0][0];

    int sign = 1;                  // 行交換による符号
    for (int k = 0; k < n - 1; ++k) {
        // 0 なら交換
        if (a[k][k] == 0) {
            int r = k + 1;
            while (r < n && a[r][k] == 0) ++r;
            if (r == n) return 0; // すべて 0 ⇒ 行列式 0
            swap(a[k], a[r]);
            sign = -sign;
        }
        long long piv = a[k][k];
        long long div = (k == 0) ? 1 : a[k - 1][k - 1];
        for (int i = k + 1; i < n; ++i) {
            for (int j = k + 1; j < n; ++j) {
                __int128 val = (__int128)a[i][j] * piv -
                               (__int128)a[i][k] * a[k][j];
                a[i][j] = (long long)(val / div); // exact division
            }
        }
    }
    return sign * a[n - 1][n - 1];
}

// 階数
int bareiss_rank(vector<vector<long long>> a) {
    int n = a.size();
    if (n == 0) return 0;
    int m = a[0].size();
    if (m == 0) return 0;

    int rank = 0;
    int row = 0; // 現在の行
    for (int col = 0; col < m && row < n; ++col) {
        // 0 以上の行番を探す
        int pivRow = row;
        while (pivRow < n && a[pivRow][col] == 0) ++pivRow;
        if (pivRow == n) continue; // この列はスキップ

        if (pivRow != row) swap(a[row], a[pivRow]); // 行交換（符号不要）

        long long piv = a[row][col];
        long long div = (row == 0) ? 1 : a[row - 1][col - 1];
        for (int i = row + 1; i < n; ++i) {
            for (int j = col + 1; j < m; ++j) {
                __int128 val = (__int128)a[i][j] * piv -
                               (__int128)a[i][col] * a[row][j];
                a[i][j] = (long long)(val / div); // exact division
            }
        }
        ++rank;
        ++row;
    }
    return rank;
}
