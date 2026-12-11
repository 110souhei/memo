// 森を動的に管理する Link-Cut Tree。頂点に値を持ち、パスの集約を取る
// op: 値の結合 (S, S) -> S、e: 単位元。逆順の集約も持つので、op は可換でなくてよい
// 頂点は 0 から n - 1。各操作は償却 O(log N)
template <typename S, typename Op>
struct LinkCutTree {
    struct Node {
        int l, r, p;   // p: splay 木の親、splay 木の根なら path-parent (なければ 0)
        bool rev;
        S val, sum, rsum;   // sum: 浅い方から順に結合したもの、rsum: 深い方から
    };
    vector<Node> d;   // d[0] は空の頂点。頂点 v は d[v + 1]
    vector<int> stk;
    Op op;
    S e;

    LinkCutTree(int n, Op op, S e) : d(n + 1, Node{0, 0, 0, false, e, e, e}), op(op), e(e) {}
    LinkCutTree(const vector<S>& v, Op op, S e) : LinkCutTree(v.size(), op, e) {
        for (int i = 0; i < (int)v.size(); i++) d[i + 1].val = d[i + 1].sum = d[i + 1].rsum = v[i];
    }

    // v を木の根にする
    void evert(int v) { make_root(v + 1); }

    // u と v を辺で結ぶ。u と v は別の木にあること
    void link(int u, int v) {
        u++, v++;
        make_root(u);
        d[u].p = v;
    }

    // 辺 u-v を切る。辺 u-v があること
    void cut(int u, int v) {
        u++, v++;
        make_root(u);
        expose(v);   // v の splay 木は u, v の 2 頂点で、v が根、u が左の子
        d[d[v].l].p = 0;
        d[v].l = 0;
        update(v);
    }

    bool connected(int u, int v) {
        u++, v++;
        expose(u);
        expose(v);
        return u == v || d[u].p;
    }

    // r を根としたときの u と v の LCA。u, v, r が同じ木になければ -1
    int lca(int u, int v, int r) {
        u++, v++, r++;
        make_root(r);
        expose(u);
        if (u != r && !d[r].p) return -1;
        int x = expose(v);
        if (u != v && !d[u].p) return -1;
        return x - 1;
    }

    S get(int v) const { return d[v + 1].val; }

    void set(int v, const S& x) {
        v++;
        splay(v);
        d[v].val = x;
        update(v);
    }

    // u から v へのパス上の値を u の側から順に結合したもの。u と v は同じ木にあること
    S prod(int u, int v) {
        u++, v++;
        make_root(u);
        expose(v);
        return d[v].sum;
    }

private:
    bool is_root(int x) const {
        int p = d[x].p;
        return d[p].l != x && d[p].r != x;
    }
    void update(int x) {
        Node& t = d[x];
        t.sum = op(op(d[t.l].sum, t.val), d[t.r].sum);
        t.rsum = op(op(d[t.r].rsum, t.val), d[t.l].rsum);
    }
    void toggle(int x) {
        if (!x) return;
        Node& t = d[x];
        swap(t.l, t.r);
        swap(t.sum, t.rsum);
        t.rev ^= 1;
    }
    void push(int x) {
        if (d[x].rev) {
            toggle(d[x].l), toggle(d[x].r);
            d[x].rev = false;
        }
    }
    // x を親の位置へ上げる。x の値の更新は splay の最後にまとめて行う
    void rotate(int x) {
        int p = d[x].p, g = d[p].p;
        if (d[p].l == x) {
            d[p].l = d[x].r, d[d[x].r].p = p;
            d[x].r = p;
        } else {
            d[p].r = d[x].l, d[d[x].l].p = p;
            d[x].l = p;
        }
        d[p].p = x, d[x].p = g;
        if (d[g].l == p) d[g].l = x;
        else if (d[g].r == p) d[g].r = x;
        update(p);
    }
    // x を splay 木の根にする。反転は根の側から先に下ろす (再帰しない)
    void splay(int x) {
        stk.push_back(x);
        for (int y = x; !is_root(y); y = d[y].p) stk.push_back(d[y].p);
        while (!stk.empty()) push(stk.back()), stk.pop_back();
        while (!is_root(x)) {
            int p = d[x].p;
            if (!is_root(p)) rotate((d[p].l == x) == (d[d[p].p].l == p) ? p : x);
            rotate(x);
        }
        update(x);
    }
    // 根から x までのパスを 1 本の splay 木にし、x をその根にする (x より深い頂点は外す)
    // 戻り値: 最後にたどった splay 木の頂点 (直前に expose した頂点との LCA になる)
    int expose(int x) {
        int rp = 0;
        for (int c = x; c; c = d[c].p) {
            splay(c);
            d[c].r = rp;
            update(c);
            rp = c;
        }
        splay(x);
        return rp;
    }
    void make_root(int x) {
        expose(x);
        toggle(x);
    }
};
