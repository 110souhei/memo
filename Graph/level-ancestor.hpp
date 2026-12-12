template <typename T = int>
struct LevelAncestor {
    int n;
    vector<int> depth;             // 根からの辺の本数 (根から届かない頂点は -1)
    vector<int> in, order;         // 長い子を先にたどる行きがけ順。order[in[v]] = v
    // 以下は頂点を行きがけ順の番号で表す。根は 0 で、根より上は 0 のままにする
    vector<int> head;              // 長い道の先頭
    vector<int> ladder;            // 道 (先頭 h、頂点数 L) ごとに ladder[h + i] = h の i + 1 個上 (0 <= i < L)
    vector<vector<int>> anc, mn;   // anc[k][x]: x の 2^k 個上、mn[k][x]: 親の番号の [x, x + 2^k) での最小

    explicit LevelAncestor(const Graph<T>& g, int root = 0) : n(g.g.size()), depth(n, -1), in(n, -1) {
        if (n == 0) return;
        vector<int> par(n, -1), sz(n, 1), len(n, 1), child(n, -1), nxt(n);
        order = {root};
        depth[root] = 0;
        for (int i = 0; i < (int)order.size(); i++) {
            int v = order[i];
            for (auto& e : g.g[v]) {
                if (depth[e.to] >= 0) continue;
                depth[e.to] = depth[v] + 1;
                par[e.to] = v;
                order.push_back(e.to);
            }
        }
        int m = order.size(), max_depth = depth[order.back()];
        for (int i = m - 1; i > 0; i--) {
            int v = order[i], p = par[v];
            sz[p] += sz[v];
            if (len[p] < len[v] + 1) len[p] = len[v] + 1, child[p] = v;
        }
        head.resize(m), ladder.resize(m);
        vector<int> up(m);
        for (int v : order) {
            int p = par[v];
            if (p < 0) in[v] = 0;
            else if (v == child[p]) in[v] = in[p] + 1;
            else in[v] = nxt[p], nxt[p] += sz[v];
            nxt[v] = in[v] + 1 + (child[v] < 0 ? 0 : sz[child[v]]);
            head[in[v]] = p >= 0 && v == child[p] ? head[in[p]] : in[v];
            up[in[v]] = p < 0 ? 0 : in[p];
        }
        for (int v = 0; v < n; v++) {
            if (in[v] >= 0) order[in[v]] = v;
        }
        for (int h = 0; h < m; h++) {
            if (head[h] != h) continue;
            for (int i = 0, x = h, l = len[order[h]]; i < l; i++) ladder[h + i] = x = up[x];
        }
        anc = {up}, mn = {up};
        for (int k = 1; (1 << k) <= max_depth; k++) {
            anc.emplace_back(m);
            for (int x = 0; x < m; x++) anc[k][x] = anc[k - 1][anc[k - 1][x]];
        }
        for (int k = 1; (1 << k) <= m; k++) {
            mn.emplace_back(m);
            for (int x = 0; x + (1 << k) <= m; x++) mn[k][x] = min(mn[k - 1][x], mn[k - 1][x + (1 << (k - 1))]);
        }
    }

    // v の k 個上の祖先 (なければ -1)
    int la(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        if (k == 0) return v;
        // 2^i 個上がった先の道は、そこから下に 2^i 個以上あるので、残り (2^i 未満) ははしごに収まる
        int i = __lg(k), x = anc[i][in[v]], h = head[x];
        k -= (1 << i) + (x - h);
        return order[k <= 0 ? h - k : ladder[h + k - 1]];
    }

    // 最小共通祖先 (根から届かない頂点があれば -1)
    int lca(int u, int v) const {
        int x = in[u], y = in[v];
        if (x < 0 || y < 0) return -1;
        if (x == y) return u;
        if (x > y) swap(x, y);
        int k = __lg(y - x);
        return order[min(mn[k][x + 1], mn[k][y - (1 << k) + 1])];
    }

    // u-v パスの辺の本数 (根から届かない頂点があれば -1)
    int dist(int u, int v) const {
        int w = lca(u, v);
        return w < 0 ? -1 : depth[u] + depth[v] - 2 * depth[w];
    }

    // u から v へ向かうパスの k 番目の頂点 (0 番目が u、なければ -1)
    int jump(int u, int v, int k) const {
        int w = lca(u, v);
        if (w < 0) return -1;
        int du = depth[u] - depth[w], dv = depth[v] - depth[w];
        if (k < 0 || k > du + dv) return -1;
        return k <= du ? la(u, k) : la(v, du + dv - k);
    }
};
