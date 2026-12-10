// 木 (森でもよい) の重心分解。par[v]: 重心木での親 (根は -1)、dep[v]: 重心木での深さ
// 重心 c が受け持つ部分は、c から dep が dep[c] より大きい頂点だけをたどって行ける範囲
template <typename T>
struct CentroidDecomposition {
    vector<int> par, dep;

    explicit CentroidDecomposition(const Graph<T>& g) {
        int n = g.g.size();
        par.assign(n, -1);
        dep.assign(n, -1);
        vector<int> sz(n), pa(n), order;
        vector<pair<int, int>> st;   // {成分の頂点, 重心木での親}
        for (int r = 0; r < n; r++) {
            if (dep[r] >= 0) continue;
            st.emplace_back(r, -1);
            while (!st.empty()) {
                auto [s, p] = st.back();
                st.pop_back();
                order.assign(1, s);
                pa[s] = -1;
                for (int i = 0; i < (int)order.size(); i++) {
                    int v = order[i];
                    for (auto& e : g.g[v]) {
                        if (e.to == pa[v] || dep[e.to] >= 0) continue;
                        pa[e.to] = v;
                        order.push_back(e.to);
                    }
                }
                for (int i = (int)order.size() - 1; i >= 0; i--) {
                    int v = order[i];
                    sz[v] = 1;
                    for (auto& e : g.g[v]) {
                        if (e.to != pa[v] && dep[e.to] < 0) sz[v] += sz[e.to];
                    }
                }
                int total = order.size(), c = s;
                while (true) {
                    int nxt = -1;
                    for (auto& e : g.g[c]) {
                        if (e.to != pa[c] && dep[e.to] < 0 && sz[e.to] * 2 > total) nxt = e.to;
                    }
                    if (nxt < 0) break;
                    c = nxt;
                }
                par[c] = p;
                dep[c] = p < 0 ? 0 : dep[p] + 1;
                for (auto& e : g.g[c]) {
                    if (dep[e.to] < 0) st.emplace_back(e.to, c);
                }
            }
        }
    }
};
