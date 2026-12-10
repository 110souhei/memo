// 根付き木の補助木 (virtual tree)。頂点の部分集合と、その 2 頂点ずつの LCA だけを残した木を作る
template <typename T>
struct AuxiliaryTree {
    int n;
    vector<int> in, dep, euler, first;
    vector<T> dist;   // 根からの辺の重みの和
    vector<vector<int>> st;   // euler 上の深さ最小の頂点の sparse table

    AuxiliaryTree(const Graph<T>& g, int root = 0) : n(g.g.size()), in(n), dep(n, 0), first(n), dist(n, T(0)) {
        // 非再帰 DFS でオイラーツアー
        vector<int> it(n, 0), par(n, -1), stk = {root};
        int t = 0;
        in[root] = t++, first[root] = 0, euler.push_back(root);
        while (!stk.empty()) {
            int v = stk.back();
            if (it[v] == (int)g.g[v].size()) {
                stk.pop_back();
                if (!stk.empty()) euler.push_back(stk.back());
                continue;
            }
            auto& e = g.g[v][it[v]++];
            if (e.to == par[v]) continue;
            par[e.to] = v, dep[e.to] = dep[v] + 1, dist[e.to] = dist[v] + e.cost;
            in[e.to] = t++, first[e.to] = euler.size(), euler.push_back(e.to);
            stk.push_back(e.to);
        }
        int m = euler.size(), lg = 1;
        while ((1 << lg) < m) lg++;
        st.assign(lg, euler);
        for (int k = 0; k + 1 < lg; k++) {
            for (int i = 0; i + (1 << (k + 1)) <= m; i++) {
                int a = st[k][i], b = st[k][i + (1 << k)];
                st[k + 1][i] = dep[a] < dep[b] ? a : b;
            }
        }
    }

    int lca(int u, int v) const {
        int l = first[u], r = first[v];
        if (l > r) swap(l, r);
        r++;
        int k = 31 - __builtin_clz(r - l);
        int a = st[k][l], b = st[k][r - (1 << k)];
        return dep[a] < dep[b] ? a : b;
    }

    // vs の補助木。{頂点 (in の順、先頭が補助木の根), 各頂点の補助木での親 (根は -1)}
    pair<vector<int>, vector<int>> build(vector<int> vs) const {
        auto cmp = [&](int a, int b) { return in[a] < in[b]; };
        sort(vs.begin(), vs.end(), cmp);
        vs.erase(unique(vs.begin(), vs.end()), vs.end());
        int k = vs.size();
        for (int i = 0; i + 1 < k; i++) vs.push_back(lca(vs[i], vs[i + 1]));
        sort(vs.begin(), vs.end(), cmp);
        vs.erase(unique(vs.begin(), vs.end()), vs.end());
        vector<int> par(vs.size(), -1);
        for (int i = 1; i < (int)vs.size(); i++) par[i] = lca(vs[i - 1], vs[i]);
        return {vs, par};
    }
};
