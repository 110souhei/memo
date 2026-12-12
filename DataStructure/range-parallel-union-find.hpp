struct RangeParallelUnionFind {
    int n, comp;
    // d[l][x] は区間 [x, x + 2^l) を 1 頂点とみた Union-Find。根なら -(サイズ)、そうでなければ親
    vector<vector<int>> d;

    explicit RangeParallelUnionFind(int n) : n(n), comp(n), d(1, vector<int>(n, -1)) {
        for (int l = 1; (1 << l) <= n; l++) d.emplace_back(n - (1 << l) + 1, -1);
    }

    int leader(int x) { return find(d[0], x); }
    bool same(int a, int b) { return leader(a) == leader(b); }
    int size(int x) { return -d[0][leader(x)]; }
    int count() const { return comp; }

    // i = 0..k-1 について a+i と b+i を併合し、実際に併合が起きた回数を返す
    // 併合が起きるたびに f(x, y) を呼ぶ (x: 併合後の代表、y: 代表でなくなった頂点)
    template <class F>
    int unite(int a, int b, int k, F f) {
        if (k <= 0 || a == b) return 0;
        int l = 31 - __builtin_clz(k), r = k - (1 << l);
        int res = merge(l, a, b, f);
        if (r > 0) res += merge(l, a + r, b + r, f);
        return res;
    }
    int unite(int a, int b, int k = 1) {
        return unite(a, b, k, [](int, int) {});
    }

private:
    static int find(vector<int>& p, int x) {
        while (p[x] >= 0) {
            if (p[p[x]] >= 0) p[x] = p[p[x]];
            x = p[x];
        }
        return x;
    }

    // 段 l で併合が起きたときだけ、半分の長さに分けて段 l-1 へ伝える (再帰の深さは O(log N))
    template <class F>
    int merge(int l, int a, int b, F& f) {
        vector<int>& p = d[l];
        int x = find(p, a), y = find(p, b);
        if (x == y) return 0;
        if (p[x] > p[y]) swap(x, y);
        p[x] += p[y];
        p[y] = x;
        if (l == 0) {
            comp--;
            f(x, y);
            return 1;
        }
        int h = 1 << (l - 1);
        int res = merge(l - 1, a, b, f);
        res += merge(l - 1, a + h, b + h, f);
        return res;
    }
};
