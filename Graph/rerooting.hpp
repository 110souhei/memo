template <typename S, typename T, typename Merge, typename AddEdge, typename AddVertex>
vector<S> rerooting(const Graph<T>& g, const S& e, const Merge& merge, const AddEdge& add_edge, const AddVertex& add_vertex) {
    int n = g.g.size();
    if (n == 0) return {};
    vector<int> ord, par(n, -1);
    vector<bool> vis(n, false);
    vector<int> st = {0};
    vis[0] = true;
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        ord.push_back(v);
        for (auto& ed : g.g[v]) {
            if (vis[ed.to]) continue;
            vis[ed.to] = true;
            par[ed.to] = v;
            st.push_back(ed.to);
        }
    }
    vector<S> sub(n, e), up(n, e), ans(n, e);
    for (int i = n - 1; i >= 0; i--) {
        int v = ord[i];
        S acc = e;
        for (auto& ed : g.g[v]) {
            if (ed.to == par[v]) continue;
            acc = merge(acc, add_edge(sub[ed.to], ed));
        }
        sub[v] = add_vertex(acc, v);
    }
    for (int v : ord) {
        int k = g.g[v].size();
        vector<S> val(k), pre(k + 1, e), suf(k + 1, e);
        for (int i = 0; i < k; i++) {
            auto& ed = g.g[v][i];
            val[i] = add_edge(ed.to == par[v] ? up[v] : sub[ed.to], ed);
        }
        for (int i = 0; i < k; i++) pre[i + 1] = merge(pre[i], val[i]);
        for (int i = k - 1; i >= 0; i--) suf[i] = merge(val[i], suf[i + 1]);
        ans[v] = add_vertex(pre[k], v);
        for (int i = 0; i < k; i++) {
            int to = g.g[v][i].to;
            if (to == par[v]) continue;
            up[to] = add_vertex(merge(pre[i], suf[i + 1]), v);
        }
    }
    return ans;
}
