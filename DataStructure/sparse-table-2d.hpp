// 2次元静的範囲最小クエリを O(1) で行うスパーステーブル
template <typename T>
struct SparseTable2D {
private:
    int H, W;
    int LOGH, LOGW;
    vector<int> lgH, lgW;
    vector<T> st;
    inline size_t idx(int k1, int k2, int i, int j) const {
        return (((size_t)k1 * (LOGW + 1) + k2) * H + i) * W + j;
    }

public:
    SparseTable2D(const vector<vector<T>>& a) {
        H = (int)a.size();
        W = (int)a[0].size();
        lgH.assign(H + 1, 0);
        for (int i = 2; i <= H; ++i) lgH[i] = lgH[i >> 1] + 1;
        lgW.assign(W + 1, 0);
        for (int i = 2; i <= W; ++i) lgW[i] = lgW[i >> 1] + 1;
        LOGH = lgH[H];
        LOGW = lgW[W];
        st.resize((size_t)(LOGH + 1) * (LOGW + 1) * H * W);

        for (int k1 = 0; k1 <= LOGH; ++k1) {
            int h = 1 << k1;
            for (int k2 = 0; k2 <= LOGW; ++k2) {
                int w = 1 << k2;
                for (int i = 0; i + h <= H; ++i) {
                    for (int j = 0; j + w <= W; ++j) {
                        if (k1 == 0 && k2 == 0) {
                            st[idx(k1, k2, i, j)] = a[i][j];
                        } else if (k1 == 0) {
                            st[idx(k1, k2, i, j)] =
                                std::min(st[idx(k1, k2 - 1, i, j)],
                                         st[idx(k1, k2 - 1, i, j + (w >> 1))]);
                        } else if (k2 == 0) {
                            st[idx(k1, k2, i, j)] =
                                std::min(st[idx(k1 - 1, k2, i, j)],
                                         st[idx(k1 - 1, k2, i + (h >> 1), j)]);
                        } else {
                            const T& v1 = st[idx(k1 - 1, k2 - 1, i, j)];
                            const T& v2 = st[idx(k1 - 1, k2 - 1, i + (h >> 1), j)];
                            const T& v3 = st[idx(k1 - 1, k2 - 1, i, j + (w >> 1))];
                            const T& v4 = st[idx(k1 - 1, k2 - 1, i + (h >> 1), j + (w >> 1))];
                            st[idx(k1, k2, i, j)] =
                                std::min(std::min(v1, v2), std::min(v3, v4));
                        }
                    }
                }
            }
        }
    }

    T query(int r1, int c1, int r2, int c2) const {
        int h = r2 - r1;
        int w = c2 - c1;
        int k1 = lgH[h];
        int k2 = lgW[w];
        int sh = 1 << k1;
        int sw = 1 << k2;
        const T& a1 = st[idx(k1, k2, r1, c1)];
        const T& a2 = st[idx(k1, k2, r1, c2 - sw)];
        const T& a3 = st[idx(k1, k2, r2 - sh, c1)];
        const T& a4 = st[idx(k1, k2, r2 - sh, c2 - sw)];
        return std::min(std::min(a1, a2), std::min(a3, a4));
    }
};
