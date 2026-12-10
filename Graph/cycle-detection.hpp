// 閉路を 1 つ探し、その辺を順に返す (なければ空)。
// 無向グラフ (directed = false) では、来た辺 (同じ idx) は戻らない。多重辺は長さ 2、自己ループは長さ 1 の閉路
template <typename T>
vector<Edge<T>> cycle_detection(const Graph<T>& g, bool directed = true) {
    int n = g.g.size();
    vector<int> state(n, 0), it(n, 0), pos(n, -1), st;   // state: 0 未訪問、1 探索中、2 済み
    vector<Edge<T>> path;   // path[i] は st[i] から st[i + 1] への辺
    for (int r = 0; r < n; r++) {
        if (state[r]) continue;
        state[r] = 1, pos[r] = 0;
        st.assign(1, r);
        path.clear();
        while (!st.empty()) {
            int v = st.back();
            if (it[v] == (int)g.g[v].size()) {
                state[v] = 2;
                st.pop_back();
                if (!path.empty()) path.pop_back();
                continue;
            }
            const Edge<T>& e = g.g[v][it[v]++];
            if (!directed && !path.empty() && e.idx == path.back().idx) continue;
            int u = e.to;
            if (state[u] == 1) {
                vector<Edge<T>> res(path.begin() + pos[u], path.end());
                res.push_back(e);
                return res;
            }
            if (state[u] == 0) {
                state[u] = 1, pos[u] = st.size();
                st.push_back(u);
                path.push_back(e);
            }
        }
    }
    return {};
}
