template <typename T>
struct LowLink {
    int n;
    vector<int> ord, low;
    vector<int> articulation;     // 関節点 (昇順)
    vector<Edge<T>> bridges;      // 橋 (from が DFS 木の親側)
    vector<bool> is_bridge;       // 辺番号 idx ごと

    explicit LowLink(const Graph<T>& g) : n(g.g.size()), ord(n, -1), low(n, 0), is_bridge(g.es, false) {
        vector<int> it(n, 0), par(n, -1), pe(n, -1);
        vector<Edge<T>> pedge(n);
        vector<bool> art(n, false);
        int k = 0;
        for (int r = 0; r < n; r++) {
            if (ord[r] >= 0) continue;
            int children = 0;
            vector<int> st = {r};
            ord[r] = low[r] = k++;
            while (!st.empty()) {
                int v = st.back();
                if (it[v] < (int)g.g[v].size()) {
                    const auto& e = g.g[v][it[v]++];
                    if (e.idx == pe[v]) continue;
                    if (ord[e.to] < 0) {
                        ord[e.to] = low[e.to] = k++;
                        par[e.to] = v, pe[e.to] = e.idx, pedge[e.to] = e;
                        if (v == r) children++;
                        st.push_back(e.to);
                    } else {
                        low[v] = min(low[v], ord[e.to]);
                    }
                } else {
                    st.pop_back();
                    int p = par[v];
                    if (p < 0) continue;
                    low[p] = min(low[p], low[v]);
                    if (ord[p] < low[v]) bridges.push_back(pedge[v]), is_bridge[pe[v]] = true;
                    if (p != r && ord[p] <= low[v]) art[p] = true;
                }
            }
            if (children >= 2) art[r] = true;
        }
        for (int v = 0; v < n; v++) {
            if (art[v]) articulation.push_back(v);
        }
    }

    // 橋を除いたときの連結成分 (二重辺連結成分) の番号。番号は 0 から
    vector<int> two_edge_components(const Graph<T>& g) const {
        vector<int> comp(n, -1);
        int c = 0;
        for (int s = 0; s < n; s++) {
            if (comp[s] >= 0) continue;
            vector<int> st = {s};
            comp[s] = c;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (auto& e : g.g[v]) {
                    if (is_bridge[e.idx] || comp[e.to] >= 0) continue;
                    comp[e.to] = c;
                    st.push_back(e.to);
                }
            }
            c++;
        }
        return comp;
    }
};
