template <typename T = int>
struct LCA {
    int n, LOG;
    vector<vector<int>> up;   // up[k][v]: v の 2^k 個上の祖先 (なければ -1)
    vector<int> depth;        // 根からの辺の本数
    vector<T> dist;           // 根からの距離 (コストの和)

    explicit LCA(const Graph<T>& g, int root = 0) : n(g.g.size()), LOG(1) {
        while ((1 << LOG) < n) LOG++;
        up.assign(LOG, vector<int>(n, -1));
        depth.assign(n, -1);
        dist.assign(n, T(0));
        vector<int> st = {root};
        depth[root] = 0;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto& e : g.g[v]) {
                if (depth[e.to] >= 0) continue;
                depth[e.to] = depth[v] + 1;
                dist[e.to] = dist[v] + e.cost;
                up[0][e.to] = v;
                st.push_back(e.to);
            }
        }
        for (int k = 1; k < LOG; k++) {
            for (int v = 0; v < n; v++) {
                up[k][v] = up[k - 1][v] < 0 ? -1 : up[k - 1][up[k - 1][v]];
            }
        }
    }

    // v の k 個上の祖先 (なければ -1)
    int la(int v, int k) const {
        if (k < 0 || k > depth[v]) return -1;
        for (int i = 0; i < LOG; i++) {
            if (k >> i & 1) v = up[i][v];
        }
        return v;
    }

    int lca(int u, int v) const {
        if (depth[u] < depth[v]) swap(u, v);
        u = la(u, depth[u] - depth[v]);
        if (u == v) return u;
        for (int k = LOG - 1; k >= 0; k--) {
            if (up[k][u] != up[k][v]) u = up[k][u], v = up[k][v];
        }
        return up[0][u];
    }

    // u-v パスの辺の本数
    int length(int u, int v) const { return depth[u] + depth[v] - 2 * depth[lca(u, v)]; }

    // u-v パスのコストの和
    T distance(int u, int v) const { return dist[u] + dist[v] - 2 * dist[lca(u, v)]; }

    // u から v へ向かうパスで k 本目の辺の先の頂点 (k が長さを超えたら -1)
    int jump(int u, int v, int k) const {
        int w = lca(u, v);
        int du = depth[u] - depth[w], dv = depth[v] - depth[w];
        if (k < 0 || k > du + dv) return -1;
        if (k <= du) return la(u, k);
        return la(v, du + dv - k);
    }
};
