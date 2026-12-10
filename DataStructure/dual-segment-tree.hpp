template <typename F, typename Composition>
struct DualSegmentTree {
    int n, sz, h;
    vector<F> lazy;
    Composition comp;
    F id;

    DualSegmentTree(int n, Composition comp, F id) : n(n), sz(1), h(0), comp(comp), id(id) {
        while (sz < n) sz <<= 1, h++;
        lazy.assign(2 * sz, id);
    }

    // [l, r) に作用素 f を (今までの作用のあとに) かける
    void apply(int l, int r, F f) {
        if (l >= r) return;
        l += sz, r += sz;
        for (int i = h; i >= 1; i--) {
            if (((l >> i) << i) != l) push(l >> i);
            if (((r >> i) << i) != r) push((r - 1) >> i);
        }
        for (; l < r; l >>= 1, r >>= 1) {
            if (l & 1) all_apply(l++, f);
            if (r & 1) all_apply(--r, f);
        }
    }

    // 位置 k にかかっている作用素 (かけた順に合成したもの)
    F get(int k) {
        k += sz;
        for (int i = h; i >= 1; i--) push(k >> i);
        return lazy[k];
    }

private:
    void all_apply(int k, const F& f) { lazy[k] = comp(lazy[k], f); }

    void push(int k) {
        all_apply(2 * k, lazy[k]);
        all_apply(2 * k + 1, lazy[k]);
        lazy[k] = id;
    }
};
