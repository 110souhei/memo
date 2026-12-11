// 永続セグメント木。1 点を変えるたびに根から葉までの O(log N) 個のノードだけを作り直し、前の版を残す
// 版は根のノード番号 (int) で表す。根 0 は「すべて e」の版 (ノード 0 は子も自分自身で、どの大きさの区間にも使い回す)
// op: 結合 (S, S) -> S、e: 単位元
template <typename S, typename Op>
struct PersistentSegmentTree {
    struct Node {
        int l, r;
        S val;
    };
    int n;
    vector<Node> d;
    Op op;
    S e;

    PersistentSegmentTree(int n, Op op, S e) : n(n), op(op), e(e) { d.push_back(Node{0, 0, e}); }

    // a = v の版を作って根を返す。v.size() == n
    int build(const vector<S>& v) { return n == 0 ? 0 : build_rec(v, 0, n); }

    // 版 t の a[k] を x にした版の根を返す (版 t は変わらない)
    int set(int t, int k, const S& x) { return update_rec(t, 0, n, k, x, false); }
    // 版 t の a[k] を op(a[k], x) にした版の根を返す
    int apply(int t, int k, const S& x) { return update_rec(t, 0, n, k, x, true); }

    S get(int t, int k) const {
        int nl = 0, nr = n;
        while (nr - nl > 1) {
            int m = nl + (nr - nl) / 2;
            if (k < m) t = d[t].l, nr = m;
            else t = d[t].r, nl = m;
        }
        return d[t].val;
    }

    // 版 t の op(a[l], ..., a[r - 1])
    S prod(int t, int l, int r) const { return l < r ? prod_rec(t, 0, n, l, r) : e; }
    S all_prod(int t) const { return d[t].val; }

    // 版 t で f(prod(t, l, r)) が true になる最大の r。f(e) は true で、f は単調 (r を増やすとどこかから false)
    template <typename F>
    int max_right(int t, int l, const F& f) const {
        S acc = e;
        return max_right_rec(0, t, 0, n, l, acc, [](const S& x, const S&) { return x; }, f);
    }
    // 2 つの版の差 sub(版 t1, 版 t0) について max_right をする (区間 k 番目など)
    // sub は op を保つこと: op(sub(a, b), sub(c, d)) == sub(op(a, c), op(b, d)) (可換群の引き算など)
    template <typename Sub, typename F>
    int max_right_diff(int t0, int t1, int l, const Sub& sub, const F& f) const {
        S acc = e;
        return max_right_rec(t0, t1, 0, n, l, acc, sub, f);
    }

private:
    int new_node(int l, int r, const S& val) {
        d.push_back(Node{l, r, val});
        return (int)d.size() - 1;
    }

    int build_rec(const vector<S>& v, int nl, int nr) {
        if (nr - nl == 1) return new_node(0, 0, v[nl]);
        int m = nl + (nr - nl) / 2;
        int L = build_rec(v, nl, m), R = build_rec(v, m, nr);
        return new_node(L, R, op(d[L].val, d[R].val));
    }

    // d への参照は push_back で無効になるので、子の番号を先に取り出しておく
    int update_rec(int t, int nl, int nr, int k, const S& x, bool app) {
        if (nr - nl == 1) return new_node(0, 0, app ? op(d[t].val, x) : x);
        int m = nl + (nr - nl) / 2;
        int L = d[t].l, R = d[t].r;
        if (k < m) L = update_rec(L, nl, m, k, x, app);
        else R = update_rec(R, m, nr, k, x, app);
        return new_node(L, R, op(d[L].val, d[R].val));
    }

    S prod_rec(int t, int nl, int nr, int l, int r) const {
        if (t == 0 || r <= nl || nr <= l) return e;
        if (l <= nl && nr <= r) return d[t].val;
        int m = nl + (nr - nl) / 2;
        return op(prod_rec(d[t].l, nl, m, l, r), prod_rec(d[t].r, m, nr, l, r));
    }

    // ノード a, b (同じ区間 [nl, nr) を受け持つ) の値を g(b の値, a の値) で見て、左から acc に足していく
    // 区間を全部足せたら nr、途中で f が false になったらその位置を返す
    template <typename G, typename F>
    int max_right_rec(int a, int b, int nl, int nr, int l, S& acc, const G& g, const F& f) const {
        if (nr <= l) return nr;
        if (l <= nl) {
            S nx = op(acc, g(d[b].val, d[a].val));
            if (f(nx)) {
                acc = nx;
                return nr;
            }
            if (nr - nl == 1) return nl;
        }
        int m = nl + (nr - nl) / 2;
        int res = max_right_rec(d[a].l, d[b].l, nl, m, l, acc, g, f);
        if (res < m) return res;
        return max_right_rec(d[a].r, d[b].r, m, nr, l, acc, g, f);
    }
};
