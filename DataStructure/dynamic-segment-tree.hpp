// 動的セグメント木。長さ n (10^18 まで) の列のうち、set / apply した添字 1 つにつきノードを 1 個だけ作る
// 1 つのノードが添字 pos の値を持ち、左の子孫の添字 < pos < 右の子孫の添字 (二分探索木)
// ノードの受け持つ区間は根が [0, n) で、子は半分ずつ。深さは ⌈log2 n⌉ + 1 以下
// op: 結合 (S, S) -> S、e: 単位元。ノード 0 は「空」を表す
template <typename S, typename Op>
struct DynamicSegmentTree {
    struct Node {
        ll pos;
        int l, r;
        S val, prod;
    };
    ll n;
    vector<Node> d;
    Op op;
    S e;
    int root = 0;

    DynamicSegmentTree(ll n, Op op, S e) : n(n), op(op), e(e) { d.push_back(Node{0, 0, 0, e, e}); }

    // a[k] を x にする
    void set(ll k, const S& x) { update(k, x, false); }
    // a[k] を op(a[k], x) にする
    void apply(ll k, const S& x) { update(k, x, true); }

    S get(ll k) const {
        int t = root;
        while (t != 0 && d[t].pos != k) t = k < d[t].pos ? d[t].l : d[t].r;
        return d[t].val;
    }

    // op(a[l], ..., a[r - 1])
    S prod(ll l, ll r) const {
        int t = root;
        while (t != 0 && (d[t].pos < l || r <= d[t].pos)) t = d[t].pos < l ? d[t].r : d[t].l;
        if (t == 0) return e;
        // [l, r) に入るもののうち一番上のノードが t。左の子孫からは l 以上、右の子孫からは r 未満を集める
        S res = d[t].val;
        for (int u = d[t].l; u != 0;) {
            if (d[u].pos < l) {
                u = d[u].r;
            } else {
                res = op(op(d[u].val, d[d[u].r].prod), res);
                u = d[u].l;
            }
        }
        for (int u = d[t].r; u != 0;) {
            if (r <= d[u].pos) {
                u = d[u].l;
            } else {
                res = op(res, op(d[d[u].l].prod, d[u].val));
                u = d[u].r;
            }
        }
        return res;
    }
    S all_prod() const { return d[root].prod; }

    // f(prod(l, r)) が true になる最大の r。f(e) は true で、f は単調 (r を増やすとどこかから false)
    template <typename F>
    ll max_right(ll l, const F& f) const {
        S acc = e;
        return max_right_rec(root, l, acc, f);
    }

private:
    void update(ll k, S x, bool app) {
        int path[64], len = 0;
        ll nl = 0, nr = n;
        int t = root;
        while (t != 0 && d[t].pos != k) {
            path[len++] = t;
            ll m = nl + (nr - nl) / 2;
            // 進む側と pos の大小が合わないときは、k をこのノードに置き、元の (pos, val) を下へ送る
            // (このとき k は木の中にない。送る添字も下にはないので、最後は必ず新しいノードになる)
            if ((k < m) != (k < d[t].pos)) swap(d[t].pos, k), swap(d[t].val, x);
            if (k < d[t].pos) nr = m, t = d[t].l;
            else nl = m, t = d[t].r;
        }
        if (t != 0) {
            d[t].val = app ? op(d[t].val, x) : x;
            path[len++] = t;
        } else {
            t = (int)d.size();
            d.push_back(Node{k, 0, 0, x, x});
            if (len == 0) {
                root = t;
            } else {
                Node& p = d[path[len - 1]];
                (k < p.pos ? p.l : p.r) = t;
            }
        }
        while (len > 0) {
            Node& v = d[path[--len]];
            v.prod = op(op(d[v.l].prod, v.val), d[v.r].prod);
        }
    }

    // t の子孫のうち添字 l 以上のものを左から acc に足していき、f が false になった添字を返す (全部足せたら n)
    // l == 0 なら t の子孫はすべて対象
    template <typename F>
    ll max_right_rec(int t, ll l, S& acc, const F& f) const {
        if (t == 0) return n;
        if (l == 0) {
            S nx = op(acc, d[t].prod);
            if (f(nx)) {
                acc = nx;
                return n;
            }
        }
        if (l <= d[t].pos) {
            ll res = max_right_rec(d[t].l, l, acc, f);
            if (res < n) return res;
            S nx = op(acc, d[t].val);
            if (!f(nx)) return d[t].pos;
            acc = nx;
            l = 0;
        }
        return max_right_rec(d[t].r, l, acc, f);
    }
};
