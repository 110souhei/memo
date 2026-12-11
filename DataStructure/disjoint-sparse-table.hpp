template <typename T, typename F>
struct DisjointSparseTable {
    vector<vector<T>> st;
    F f;

    // st[k][i]: i を含む幅 2^(k+1) のブロックの中央を c として、i < c なら [i, c)、i >= c なら [c, i] の f の値
    // st[0] は v そのもの
    DisjointSparseTable(const vector<T>& v, F f) : f(f) {
        int n = v.size(), h = 1;
        while ((1 << h) < n) h++;
        st.assign(h, v);
        for (int k = 1; k < h; k++) {
            int s = 1 << k;
            auto& t = st[k];
            for (int c = s; c < n; c += 2 * s) {
                for (int i = c - 2; i >= c - s; i--) t[i] = f(v[i], t[i + 1]);
                int e = min(c + s, n);
                for (int i = c + 1; i < e; i++) t[i] = f(t[i - 1], v[i]);
            }
        }
    }

    // [l, r) の f の値 (左から順に結合)。l < r
    T query(int l, int r) const {
        r--;
        if (l == r) return st[0][l];
        int k = __lg(l ^ r);
        return f(st[k][l], st[k][r]);
    }
};
