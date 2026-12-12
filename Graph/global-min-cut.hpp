// 無向グラフの全域最小カット (Stoer-Wagner)。{値, 片側の頂点集合 (昇順)}。N <= 1 なら {0, {}}。O(N^3)
template <typename T>
pair<T, vector<int>> global_min_cut(const Graph<T>& g) {
    int n = g.g.size();
    if (n <= 1) return {T(0), {}};
    vector<T> w(n * n, T(0));   // 隣接行列 (自己ループは無視)
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) {
            if (e.to != v) w[v * n + e.to] += e.cost;
        }
    }
    vector<int> vs(n);                 // 残っている (縮約後の) 頂点
    vector<vector<int>> grp(n);        // grp[v]: v にまとめた元の頂点
    for (int v = 0; v < n; v++) vs[v] = v, grp[v] = {v};
    vector<T> key(n);
    vector<bool> added(n);
    T best = T(0);
    vector<int> best_set;
    for (int m = n; m > 1; m--) {
        // 最大隣接順序で並べ、最後の 2 頂点 prev, last を求める
        for (int i = 0; i < m; i++) key[vs[i]] = T(0), added[vs[i]] = false;
        int prev = -1, last = -1;
        for (int i = 0; i < m; i++) {
            int sel = -1;
            for (int j = 0; j < m; j++) {
                int v = vs[j];
                if (!added[v] && (sel < 0 || key[v] > key[sel])) sel = v;
            }
            added[sel] = true;
            prev = last, last = sel;
            for (int j = 0; j < m; j++) {
                int v = vs[j];
                if (!added[v]) key[v] += w[sel * n + v];
            }
        }
        // key[last] は grp[last] とそれ以外の間のカット
        if (best_set.empty() || key[last] < best) best = key[last], best_set = grp[last];
        // last を prev に縮約する
        for (int j = 0; j < m; j++) {
            int v = vs[j];
            if (v == prev || v == last) continue;
            w[prev * n + v] += w[last * n + v];
            w[v * n + prev] = w[prev * n + v];
        }
        grp[prev].insert(grp[prev].end(), grp[last].begin(), grp[last].end());
        int pos = find(vs.begin(), vs.begin() + m, last) - vs.begin();
        swap(vs[pos], vs[m - 1]);
    }
    sort(best_set.begin(), best_set.end());
    return {best, best_set};
}
