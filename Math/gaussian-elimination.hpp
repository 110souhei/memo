template <typename T>
bool gauss_is_zero(const T& x) {
    if constexpr (is_floating_point_v<T>) return abs(x) < 1e-9;
    else return x == T(0);
}

// 列 c で r 行目以降から選ぶピボット (なければ -1)。浮動小数点なら絶対値最大
template <typename T>
int gauss_pivot(const vector<vector<T>>& a, int r, int c) {
    int p = -1;
    for (int i = r; i < (int)a.size(); i++) {
        if (gauss_is_zero(a[i][c])) continue;
        if constexpr (is_floating_point_v<T>) {
            if (p < 0 || abs(a[i][c]) > abs(a[p][c])) p = i;
        } else {
            return i;
        }
    }
    return p;
}

// a を行簡約階段形にし、ピボット列の列を返す (長さ = ランク)。掃き出すのは先頭 w 列 (w < 0 なら全列)
template <typename T>
vector<int> gaussian_elimination(vector<vector<T>>& a, int w = -1) {
    int h = a.size();
    vector<int> piv;
    if (h == 0) return piv;
    if (w < 0) w = a[0].size();
    int W = a[0].size();
    for (int c = 0, r = 0; c < w && r < h; c++) {
        int p = gauss_pivot(a, r, c);
        if (p < 0) continue;
        swap(a[r], a[p]);
        T inv = T(1) / a[r][c];
        for (int j = c; j < W; j++) a[r][j] *= inv;
        for (int i = 0; i < h; i++) {
            if (i == r || gauss_is_zero(a[i][c])) continue;
            T f = a[i][c];
            for (int j = c; j < W; j++) a[i][j] -= f * a[r][j];
        }
        piv.push_back(c);
        r++;
    }
    return piv;
}

template <typename T>
int matrix_rank(vector<vector<T>> a) {
    return gaussian_elimination(a).size();
}

template <typename T>
T determinant(vector<vector<T>> a) {
    int n = a.size();
    T res = T(1);
    for (int c = 0; c < n; c++) {
        int p = gauss_pivot(a, c, c);
        if (p < 0) return T(0);
        if (p != c) swap(a[c], a[p]), res = -res;
        res *= a[c][c];
        T inv = T(1) / a[c][c];
        for (int i = c + 1; i < n; i++) {
            if (gauss_is_zero(a[i][c])) continue;
            T f = a[i][c] * inv;
            for (int j = c; j < n; j++) a[i][j] -= f * a[c][j];
        }
    }
    return res;
}

// 逆行列。正則でなければ空
template <typename T>
vector<vector<T>> matrix_inverse(const vector<vector<T>>& a) {
    int n = a.size();
    vector<vector<T>> b(n, vector<T>(2 * n, T(0)));
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) b[i][j] = a[i][j];
        b[i][n + i] = T(1);
    }
    if ((int)gaussian_elimination(b, n).size() < n) return {};
    vector<vector<T>> res(n);
    for (int i = 0; i < n; i++) res[i].assign(b[i].begin() + n, b[i].end());
    return res;
}

// A x = b (A は h × w)。解がなければ空。
// あれば先頭が解の 1 つ、残りが A v = 0 の解空間の基底 (w - ランク 本)
template <typename T>
vector<vector<T>> linear_equation(const vector<vector<T>>& A, const vector<T>& b) {
    int h = A.size(), w = A[0].size();
    vector<vector<T>> a(h, vector<T>(w + 1));
    for (int i = 0; i < h; i++) {
        for (int j = 0; j < w; j++) a[i][j] = A[i][j];
        a[i][w] = b[i];
    }
    vector<int> piv = gaussian_elimination(a, w);
    int r = piv.size();
    for (int i = r; i < h; i++) {
        if (!gauss_is_zero(a[i][w])) return {};
    }
    vector<vector<T>> res(1, vector<T>(w, T(0)));
    for (int i = 0; i < r; i++) res[0][piv[i]] = a[i][w];
    vector<bool> is_piv(w, false);
    for (int c : piv) is_piv[c] = true;
    for (int f = 0; f < w; f++) {
        if (is_piv[f]) continue;
        vector<T> v(w, T(0));
        v[f] = T(1);
        for (int i = 0; i < r; i++) v[piv[i]] = -a[i][f];
        res.push_back(v);
    }
    return res;
}
