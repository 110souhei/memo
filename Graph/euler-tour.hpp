template <typename T = int>
struct EulerTour {
    vector<int> in, out;  // 頂点 v の部分木は order の区間 [in[v], out[v])
    vector<int> order;    // 行きがけ順に並べた頂点
    vector<int> par;      // 親 (根と、たどれなかった頂点は -1)
    vector<int> depth;    // 根からの辺の本数
    vector<T> dist;       // 根からの辺の重みの和

    EulerTour() = default;

    explicit EulerTour(const Graph<T>& g, int root = 0) {
        int n = g.g.size();
        in.assign(n, -1), out.assign(n, -1), par.assign(n, -1), depth.assign(n, 0), dist.assign(n, T());
        order.reserve(n);
        // 再帰の代わりのスタック。it[v] は v の次に見る辺の位置
        vector<int> it(n, 0), st;
        st.reserve(n);
        in[root] = 0;
        order.push_back(root);
        st.push_back(root);
        while (!st.empty()) {
            int v = st.back();
            if (it[v] < (int)g.g[v].size()) {
                const auto& e = g.g[v][it[v]++];
                int to = e.to;
                if (in[to] != -1) continue;  // 親 (と、木でないときの訪問済みの頂点) は飛ばす
                par[to] = v;
                depth[to] = depth[v] + 1;
                dist[to] = dist[v] + e.cost;
                in[to] = order.size();
                order.push_back(to);
                st.push_back(to);
            } else {
                out[v] = order.size();
                st.pop_back();
            }
        }
    }

    // u が v の祖先か (u == v も含む)
    bool is_ancestor(int u, int v) const { return in[u] <= in[v] && in[v] < out[u]; }
};
