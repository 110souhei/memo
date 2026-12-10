// 全ての辺をちょうど 1 回ずつ通る路 (オイラー路) の辺を順に返す。{あるか, 辺の列}
// 有向なら add_d_edge、無向なら add_edge で作ったグラフ。辺は idx で区別する (無向は同じ idx の 2 つで 1 本)
// start >= 0 ならそこから始まるものを探す。辺がなければ {true, {}}
template <typename T>
pair<bool, vector<Edge<T>>> eulerian_trail(const Graph<T>& g, bool directed = true, int start = -1) {
    int n = g.g.size(), ne = 0;
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) ne = max(ne, e.idx + 1);
    }
    vector<int> deg(n, 0);   // 有向: 出次数 - 入次数、無向: 次数
    int m = 0;
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) {
            m++;
            if (directed) deg[v]++, deg[e.to]--;
            else deg[v]++;
        }
    }
    if (!directed) m /= 2;
    if (m == 0) return {true, {}};
    int s = -1, odd = 0;
    for (int v = 0; v < n; v++) {
        if (directed) {
            if (deg[v] == 1) odd++, s = v;
            else if (deg[v] != 0 && deg[v] != -1) return {false, {}};
        } else if (deg[v] % 2) {
            odd++;
            if (s < 0) s = v;
        }
    }
    if (odd > (directed ? 1 : 2)) return {false, {}};
    if (s < 0) {
        for (int v = 0; v < n && s < 0; v++) if (!g.g[v].empty()) s = v;
    }
    if (start >= 0) {
        if (odd > 0 && start != s && (directed || deg[start] % 2 == 0)) return {false, {}};
        if (odd == 0 && g.g[start].empty()) return {false, {}};
        s = start;
    }
    vector<bool> used(ne, false);
    vector<int> it(n, 0);
    // Hierholzer 法。st の頂点 i + 1 には辺 path[i] で来た
    vector<int> st = {s};
    vector<Edge<T>> path, res;
    while (!st.empty()) {
        int v = st.back();
        while (it[v] < (int)g.g[v].size() && used[g.g[v][it[v]].idx]) it[v]++;
        if (it[v] < (int)g.g[v].size()) {
            const Edge<T>& e = g.g[v][it[v]++];
            used[e.idx] = true;
            st.push_back(e.to);
            path.push_back(e);
        } else {
            st.pop_back();
            if (!path.empty()) res.push_back(path.back()), path.pop_back();
        }
    }
    if ((int)res.size() != m) return {false, {}};
    reverse(res.begin(), res.end());
    return {true, res};
}
