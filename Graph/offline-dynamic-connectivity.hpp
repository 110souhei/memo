// オフライン動的連結性。辺の追加・削除とクエリを先に全部受け取り、run でまとめて答える
// 時間軸のセグメント木に辺の生存区間を載せ、Undo 可能 Union-Find で DFS する。O(Q log Q log N)
struct OfflineDynamicConnectivity {
    // 操作を取り消せる Union-Find。経路圧縮をしないので find は O(log N)
    struct RollbackUnionFind {
        vector<int> d;   // 根なら -(サイズ)、そうでなければ親
        vector<ll> s;    // 部分木の値の和 (根なら連結成分の和)
        vector<pair<int, int>> hist;   // {根の下につないだ頂点, その元の d}
        int comp;

        explicit RollbackUnionFind(const vector<ll>& a) : d(a.size(), -1), s(a), comp(a.size()) {}

        int find(int x) const {
            while (d[x] >= 0) x = d[x];
            return x;
        }
        bool same(int a, int b) const { return find(a) == find(b); }
        int size(int x) const { return -d[find(x)]; }
        ll sum(int x) const { return s[find(x)]; }
        int count() const { return comp; }

        void unite(int a, int b) {
            a = find(a), b = find(b);
            if (a == b) return;
            if (d[a] > d[b]) swap(a, b);
            hist.emplace_back(b, d[b]);
            d[a] += d[b];
            d[b] = a;
            s[a] += s[b];
            comp--;
        }

        // 取り消さない加算。v から根までの部分木の和に足すので、後で unite を取り消しても正しい
        void add(int v, ll x) {
            while (true) {
                s[v] += x;
                if (d[v] < 0) break;
                v = d[v];
            }
        }

        int snapshot() const { return hist.size(); }
        void rollback(int t) {
            while ((int)hist.size() > t) {
                auto [b, db] = hist.back();
                hist.pop_back();
                int a = d[b];
                d[a] -= db;
                d[b] = db;
                s[a] -= s[b];
                comp++;
            }
        }
    };

    struct Op {
        int type, a, b;   // 0: same, 1: size, 2: count, 3: sum, 4: add_value
        ll x;
    };
    struct EdgeEvent {
        int u, v, t, d;   // t: 時刻 (それまでの Op の数)、d: +1 追加 / -1 削除
    };

    vector<ll> init;   // 頂点の初めの値
    vector<Op> ops;   // 時刻ごとの操作 (セグメント木の葉)
    vector<EdgeEvent> es;
    int nq = 0;

    explicit OfflineDynamicConnectivity(int n) : init(n, 0) {}
    explicit OfflineDynamicConnectivity(const vector<ll>& a) : init(a) {}

    // 辺 (u, v) を 1 本足す。多重辺・自己ループもよい
    void add_edge(int u, int v) {
        if (u > v) swap(u, v);
        if (u != v) es.push_back({u, v, (int)ops.size(), 1});
    }
    // 辺 (u, v) を 1 本消す。今ある辺に限る
    void erase_edge(int u, int v) {
        if (u > v) swap(u, v);
        if (u != v) es.push_back({u, v, (int)ops.size(), -1});
    }
    void add_value(int v, ll x) { ops.push_back({4, v, 0, x}); }

    // 答えを求めるクエリ。戻り値は run の結果での添字
    int query_same(int u, int v) { return push_query(0, u, v); }
    int query_size(int v) { return push_query(1, v, 0); }
    int query_count() { return push_query(2, 0, 0); }
    int query_sum(int v) { return push_query(3, v, 0); }

    // クエリの答えを、クエリを足した順に返す (same は 0 / 1)
    vector<ll> run() {
        int L = ops.size(), lg = 0;
        vector<ll> res;
        res.reserve(nq);
        if (L == 0) return res;
        while ((1 << lg) < L) lg++;
        int sz = 1 << lg;
        // 同じ辺が 1 本以上ある時刻の区間 [l, r) を求める
        stable_sort(es.begin(), es.end(), [](const EdgeEvent& x, const EdgeEvent& y) {
            return x.u != y.u ? x.u < y.u : x.v < y.v;
        });
        vector<array<int, 4>> iv;   // {u, v, l, r}
        for (int i = 0, j; i < (int)es.size(); i = j) {
            int cnt = 0, l = 0;
            for (j = i; j < (int)es.size() && es[j].u == es[i].u && es[j].v == es[i].v; j++) {
                if (es[j].d > 0) {
                    if (cnt++ == 0) l = es[j].t;
                } else if (cnt > 0 && --cnt == 0 && l < es[j].t) {
                    iv.push_back({es[i].u, es[i].v, l, es[j].t});
                }
            }
            if (cnt > 0 && l < L) iv.push_back({es[i].u, es[i].v, l, L});
        }
        // 区間をセグメント木の節点に載せる。節点 k の辺は ed[st[k] .. st[k + 1])
        vector<int> st(2 * sz + 1, 0);
        auto each = [&](int l, int r, auto f) {
            for (l += sz, r += sz; l < r; l >>= 1, r >>= 1) {
                if (l & 1) f(l++);
                if (r & 1) f(--r);
            }
        };
        for (auto& e : iv) each(e[2], e[3], [&](int k) { st[k + 1]++; });
        for (int k = 0; k < 2 * sz; k++) st[k + 1] += st[k];
        vector<pair<int, int>> ed(st[2 * sz]);
        vector<int> pos(st.begin(), st.end() - 1);
        for (auto& e : iv) each(e[2], e[3], [&](int k) { ed[pos[k]++] = {e[0], e[1]}; });
        // 非再帰 DFS。節点に入るときに辺をつなぎ、出るときに戻す
        RollbackUnionFind uf(init);
        vector<int> snap(lg + 1);
        int k = 1, dep = 0;
        while (true) {
            snap[dep] = uf.snapshot();
            for (int i = st[k]; i < st[k + 1]; i++) uf.unite(ed[i].first, ed[i].second);
            if (k < sz) {
                k <<= 1, dep++;
                continue;
            }
            const Op& o = ops[k - sz];
            if (o.type == 0) res.push_back(uf.same(o.a, o.b));
            else if (o.type == 1) res.push_back(uf.size(o.a));
            else if (o.type == 2) res.push_back(uf.count());
            else if (o.type == 3) res.push_back(uf.sum(o.a));
            else uf.add(o.a, o.x);
            // 右の兄弟に葉 (時刻 < L) があればそこへ、なければ親に戻る
            while (true) {
                uf.rollback(snap[dep]);
                if (k == 1) return res;
                if (k & 1) {
                    k >>= 1, dep--;
                    continue;
                }
                k++;
                if ((k << (lg - dep)) - sz < L) break;
            }
        }
    }

    int push_query(int type, int a, int b) {
        ops.push_back({type, a, b, 0});
        return nq++;
    }
};
