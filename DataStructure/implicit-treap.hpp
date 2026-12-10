// 列を平衡二分木で持つ (添字で分割・併合する treap)。位置への挿入・削除、区間の反転・作用・集約
// f: 値の結合 (T, T) -> T、g: 作用 (T, E) -> T、h: 作用の合成 (E, E) -> E、ti / ei: 単位元
// 反転のため逆順の集約も持つので、f は可換でなくてよい
template <typename T, typename E, typename F, typename G, typename H>
struct ImplicitTreap {
    struct Node {
        int l, r, cnt;
        unsigned pri;
        T val, sum, rsum;
        E lazy;
        bool rev;
    };
    vector<Node> d;
    int root = 0;
    F f;
    G g;
    H h;
    T ti;
    E ei;
    mt19937 rng;

    ImplicitTreap(F f, G g, H h, T ti, E ei)
        : f(f), g(g), h(h), ti(ti), ei(ei), rng(chrono::steady_clock::now().time_since_epoch().count()) {
        d.push_back(Node{0, 0, 0, 0, ti, ti, ti, ei, false});
    }
    ImplicitTreap(const vector<T>& v, F f, G g, H h, T ti, E ei) : ImplicitTreap(f, g, h, ti, ei) {
        for (auto& x : v) push_back(x);
    }

    int size() const { return d[root].cnt; }

    void insert(int pos, const T& x) {
        d.push_back(Node{0, 0, 1, (unsigned)rng(), x, x, x, ei, false});
        int nd = d.size() - 1;
        auto [a, b] = split(root, pos);
        root = merge(merge(a, nd), b);
    }
    void push_back(const T& x) { insert(size(), x); }

    void erase(int pos) {
        auto [a, b] = split(root, pos);
        auto [m, c] = split(b, 1);
        root = merge(a, c);
    }

    // [l, r) の集約
    T prod(int l, int r) {
        if (l >= r) return ti;
        auto [a, m, c] = split3(l, r);
        T res = d[m].sum;
        root = merge(merge(a, m), c);
        return res;
    }
    T get(int pos) { return prod(pos, pos + 1); }

    void set(int pos, const T& x) {
        auto [a, m, c] = split3(pos, pos + 1);
        push(m);
        d[m].val = x;
        update(m);
        root = merge(merge(a, m), c);
    }

    // [l, r) に x を作用させる
    void apply(int l, int r, const E& x) {
        if (l >= r) return;
        auto [a, m, c] = split3(l, r);
        all_apply(m, x);
        root = merge(merge(a, m), c);
    }

    // [l, r) を反転する
    void reverse(int l, int r) {
        if (l >= r) return;
        auto [a, m, c] = split3(l, r);
        toggle(m);
        root = merge(merge(a, m), c);
    }

    vector<T> to_vector() {
        vector<T> res;
        vector<int> st;
        int t = root;
        while (t || !st.empty()) {
            while (t) push(t), st.push_back(t), t = d[t].l;
            t = st.back();
            st.pop_back();
            res.push_back(d[t].val);
            t = d[t].r;
        }
        return res;
    }

private:
    void update(int t) {
        Node& x = d[t];
        x.cnt = d[x.l].cnt + d[x.r].cnt + 1;
        x.sum = f(f(d[x.l].sum, x.val), d[x.r].sum);
        x.rsum = f(f(d[x.r].rsum, x.val), d[x.l].rsum);
    }
    void all_apply(int t, const E& e) {
        if (!t) return;
        Node& x = d[t];
        x.val = g(x.val, e), x.sum = g(x.sum, e), x.rsum = g(x.rsum, e);
        x.lazy = h(x.lazy, e);
    }
    void toggle(int t) {
        if (!t) return;
        Node& x = d[t];
        swap(x.l, x.r);
        swap(x.sum, x.rsum);
        x.rev ^= 1;
    }
    void push(int t) {
        if (d[t].rev) {
            toggle(d[t].l), toggle(d[t].r);
            d[t].rev = false;
        }
        if (d[t].lazy != ei) {
            all_apply(d[t].l, d[t].lazy), all_apply(d[t].r, d[t].lazy);
            d[t].lazy = ei;
        }
    }
    // 先頭 k 個とそれ以外に分ける
    pair<int, int> split(int t, int k) {
        if (!t) return {0, 0};
        push(t);
        if (k <= d[d[t].l].cnt) {
            auto [a, b] = split(d[t].l, k);
            d[t].l = b;
            update(t);
            return {a, t};
        }
        auto [a, b] = split(d[t].r, k - d[d[t].l].cnt - 1);
        d[t].r = a;
        update(t);
        return {t, b};
    }
    int merge(int a, int b) {
        if (!a || !b) return a ? a : b;
        if (d[a].pri > d[b].pri) {
            push(a);
            d[a].r = merge(d[a].r, b);
            update(a);
            return a;
        }
        push(b);
        d[b].l = merge(a, d[b].l);
        update(b);
        return b;
    }
    tuple<int, int, int> split3(int l, int r) {
        auto [a, b] = split(root, l);
        auto [m, c] = split(b, r - l);
        return {a, m, c};
    }
};
