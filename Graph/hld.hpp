template <typename T = int>
struct HLD {
    int n;
    vector<int> par, sz, depth, head, in, out, order;   // order[in[v]] = v、部分木は [in[v], out[v])

    explicit HLD(const Graph<T>& g, int root = 0) : n(g.g.size()), par(n, -1), sz(n, 1), depth(n, 0), head(n, root), in(n, -1), out(n, -1) {
        vector<int> ord, st = {root}, heavy(n, -1);
        vector<bool> vis(n, false);
        vis[root] = true;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            ord.push_back(v);
            for (auto& e : g.g[v]) {
                if (vis[e.to]) continue;
                vis[e.to] = true;
                par[e.to] = v, depth[e.to] = depth[v] + 1;
                st.push_back(e.to);
            }
        }
        for (int i = (int)ord.size() - 1; i > 0; i--) sz[par[ord[i]]] += sz[ord[i]];
        for (int v : ord) {
            for (auto& e : g.g[v]) {
                if (e.to == par[v]) continue;
                if (heavy[v] < 0 || sz[e.to] > sz[heavy[v]]) heavy[v] = e.to;
            }
        }
        st = {root};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            in[v] = order.size();
            order.push_back(v);
            for (auto& e : g.g[v]) {
                if (e.to == par[v] || e.to == heavy[v]) continue;
                head[e.to] = e.to;
                st.push_back(e.to);
            }
            if (heavy[v] >= 0) head[heavy[v]] = head[v], st.push_back(heavy[v]);
        }
        for (int v = 0; v < n; v++) {
            if (in[v] >= 0) out[v] = in[v] + sz[v];
        }
    }

    int lca(int u, int v) const {
        while (head[u] != head[v]) {
            if (in[head[u]] > in[head[v]]) u = par[head[u]];
            else v = par[head[v]];
        }
        return in[u] < in[v] ? u : v;
    }

    int dist(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    // v の k 個上の祖先 (なければ -1)
    int la(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        while (true) {
            int h = head[v];
            if (in[v] - k >= in[h]) return order[in[v] - k];
            k -= in[v] - in[h] + 1;
            v = par[h];
        }
    }

    // u-v パスを覆う in の半開区間の列。edge = true なら lca を除く (辺の値を子の頂点に置くとき)
    vector<pair<int, int>> path(int u, int v, bool edge = false) const {
        vector<pair<int, int>> res;
        while (head[u] != head[v]) {
            if (in[head[u]] < in[head[v]]) swap(u, v);
            res.emplace_back(in[head[u]], in[u] + 1);
            u = par[head[u]];
        }
        if (in[u] > in[v]) swap(u, v);
        if (in[u] + edge < in[v] + 1) res.emplace_back(in[u] + edge, in[v] + 1);
        return res;
    }

    pair<int, int> subtree(int v) const { return {in[v], out[v]}; }
};
