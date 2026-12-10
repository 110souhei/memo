template <typename T, typename F>
struct SparseTable {
    vector<vector<T>> st;
    vector<int> lg;
    F f;

    SparseTable(const vector<T>& v, F f) : f(f) {
        int n = v.size();
        lg.assign(n + 1, 0);
        for (int i = 2; i <= n; i++) lg[i] = lg[i >> 1] + 1;
        st.assign(lg[n] + 1, v);
        for (int k = 1; (1 << k) <= n; k++) {
            for (int i = 0; i + (1 << k) <= n; i++) {
                st[k][i] = f(st[k - 1][i], st[k - 1][i + (1 << (k - 1))]);
            }
        }
    }

    // [l, r) の f の値。l < r
    T query(int l, int r) const {
        int k = lg[r - l];
        return f(st[k][l], st[k][r - (1 << k)]);
    }
};
