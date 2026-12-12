// 無向グラフ g の最大独立集合 (頂点の列、昇順)。N <= 64。自己ループのある頂点は使わない。O(1.381^N N) 程度
template <typename T>
vector<int> maximum_independent_set(const Graph<T>& g) {
    using ull = unsigned long long;
    int n = g.g.size();
    vector<ull> adj(n, 0);
    ull all = n == 64 ? ~0ull : (1ull << n) - 1;
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) {
            if (e.to == v) all &= ~(1ull << v);
            else adj[v] |= 1ull << e.to, adj[e.to] |= 1ull << v;
        }
    }
    ull best = 0;
    int best_cnt = 0;
    // rem: まだ決めていない頂点、cur: 取った頂点 (cnt 個)
    auto dfs = [&](auto&& self, ull rem, ull cur, int cnt) -> void {
        int v = -1;
        while (rem) {
            // 次数 <= 1 の頂点は取ってよい。すべて次数 2 なら閉路の和なので、どの頂点を取ってもよい
            int mx = -1;
            bool upd = false;
            for (ull s = rem; s; s &= s - 1) {
                int u = __builtin_ctzll(s);
                if (!(rem >> u & 1)) continue;
                int d = __builtin_popcountll(adj[u] & rem);
                if (d <= 1) cur |= 1ull << u, cnt++, rem &= ~(adj[u] | 1ull << u), upd = true;
                else if (d > mx) mx = d, v = u;
            }
            if (upd) continue;
            if (mx >= 3) break;
            cur |= 1ull << v, cnt++, rem &= ~(adj[v] | 1ull << v);
        }
        if (!rem) {
            if (cnt > best_cnt) best_cnt = cnt, best = cur;
            return;
        }
        if (cnt + __builtin_popcountll(rem) <= best_cnt) return;
        // 次数 3 以上の v を取らない / 取る で分岐
        self(self, rem & ~(1ull << v), cur, cnt);
        self(self, rem & ~(adj[v] | 1ull << v), cur | 1ull << v, cnt + 1);
    };
    dfs(dfs, all, 0, 0);
    vector<int> res;
    for (int v = 0; v < n; v++) {
        if (best >> v & 1) res.push_back(v);
    }
    return res;
}
