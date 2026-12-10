template <typename T>
struct MergeSortTree {
    int n = 0, sz = 1;
    vector<vector<T>> seg;  // seg[k]: ノード k が受け持つ区間の値を昇順に並べたもの
    vector<vector<T>> acc;  // acc[k][i]: seg[k] の先頭 i 個の和

    MergeSortTree() = default;

    explicit MergeSortTree(const vector<T>& a) : n(a.size()) {
        while (sz < n) sz <<= 1;
        seg.assign(2 * sz, {});
        for (int i = 0; i < n; i++) seg[sz + i] = {a[i]};
        for (int k = sz - 1; k > 0; k--) {
            const auto &L = seg[2 * k], &R = seg[2 * k + 1];
            seg[k].resize(L.size() + R.size());
            merge(L.begin(), L.end(), R.begin(), R.end(), seg[k].begin());
        }
        acc.assign(2 * sz, {});
        for (int k = 1; k < 2 * sz; k++) {
            acc[k].assign(seg[k].size() + 1, T());
            for (int i = 0; i < (int)seg[k].size(); i++) acc[k][i + 1] = acc[k][i] + seg[k][i];
        }
    }

    // [l, r) をちょうど覆うノードそれぞれに f(k) を呼ぶ
    template <typename F>
    void visit(int l, int r, F f) const {
        for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
            if (l & 1) f(l++);
            if (r & 1) f(--r);
        }
    }

    // [l, r) の中で x 未満の個数
    int count_less(int l, int r, const T& x) const {
        int res = 0;
        visit(l, r, [&](int k) { res += lower_bound(seg[k].begin(), seg[k].end(), x) - seg[k].begin(); });
        return res;
    }

    // [l, r) の中で x 以下の個数
    int count_less_equal(int l, int r, const T& x) const {
        int res = 0;
        visit(l, r, [&](int k) { res += upper_bound(seg[k].begin(), seg[k].end(), x) - seg[k].begin(); });
        return res;
    }

    // [l, r) の中で lo 以上 hi 未満の個数
    int count_range(int l, int r, const T& lo, const T& hi) const {
        if (!(lo < hi)) return 0;
        return count_less(l, r, hi) - count_less(l, r, lo);
    }

    // [l, r) の中で x 未満の値の和
    T sum_less(int l, int r, const T& x) const {
        T res = T();
        visit(l, r, [&](int k) { res += acc[k][lower_bound(seg[k].begin(), seg[k].end(), x) - seg[k].begin()]; });
        return res;
    }

    // [l, r) を昇順に並べたときの k 番目 (0-indexed) の値。0 <= k < r - l
    T kth(int l, int r, int k) const {
        const auto& all = seg[1];
        // count_less(all[i]) <= k となる最大の i を二分探索する
        int ok = 0, ng = n;
        while (ng - ok > 1) {
            int mid = (ok + ng) / 2;
            (count_less(l, r, all[mid]) <= k ? ok : ng) = mid;
        }
        return all[ok];
    }
};
