// 有向グラフの支配木 (Lengauer-Tarjan)。idom[v]: root から v への全ての路が通る、v に最も近い頂点
// idom[root] = root、root から行けない頂点は -1。O(M log N)
template <typename T>
vector<int> dominator_tree(const Graph<T>& g, int root) {
    int n = g.g.size();
    vector<vector<int>> rg(n);
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) rg[e.to].push_back(v);
    }
    // 非再帰 DFS で行きがけ順の番号を振る
    vector<int> idx(n, -1), ord, par(n, -1), it(n, 0), stk = {root};
    idx[root] = 0, ord.push_back(root);
    while (!stk.empty()) {
        int v = stk.back();
        if (it[v] == (int)g.g[v].size()) {
            stk.pop_back();
            continue;
        }
        int u = g.g[v][it[v]++].to;
        if (idx[u] >= 0) continue;
        idx[u] = ord.size(), ord.push_back(u), par[u] = v;
        stk.push_back(u);
    }
    int m = ord.size();
    // 以下、頂点は行きがけ順の番号で扱う
    vector<int> semi(m), label(m), anc(m, -1), dom(m), path;
    vector<vector<int>> bucket(m);
    iota(semi.begin(), semi.end(), 0);
    iota(label.begin(), label.end(), 0);
    auto eval = [&](int v) {
        if (anc[v] < 0) return v;
        int x = v;
        while (anc[anc[x]] >= 0) path.push_back(x), x = anc[x];
        while (!path.empty()) {
            int y = path.back();
            path.pop_back();
            if (semi[label[anc[y]]] < semi[label[y]]) label[y] = label[anc[y]];
            anc[y] = anc[anc[y]];
        }
        return label[v];
    };
    for (int i = m - 1; i >= 1; i--) {
        int w = ord[i], p = idx[par[w]];
        for (int v : rg[w]) {
            if (idx[v] < 0) continue;
            semi[i] = min(semi[i], semi[eval(idx[v])]);
        }
        bucket[semi[i]].push_back(i);
        anc[i] = p;
        for (int v : bucket[p]) {
            int u = eval(v);
            dom[v] = semi[u] < semi[v] ? u : p;
        }
        bucket[p].clear();
    }
    for (int i = 1; i < m; i++) {
        if (dom[i] != semi[i]) dom[i] = dom[dom[i]];
    }
    vector<int> idom(n, -1);
    idom[root] = root;
    for (int i = 1; i < m; i++) idom[ord[i]] = ord[dom[i]];
    return idom;
}
