// ハンガリアン法。n × m (n <= m) のコスト行列で、各行に異なる列を割り当てる最小コスト
// {最小コスト, 各行に割り当てた列} を返す。O(n^2 m)
template <typename T>
pair<T, vector<int>> hungarian(const vector<vector<T>>& a) {
    int n = a.size();
    if (n == 0) return {T(0), {}};
    int m = a[0].size();
    assert(n <= m);
    // u, v: 行と列のポテンシャル (1-indexed、列 0 は番兵)。p[j]: 列 j に割り当てた行 (0 なら空き)
    vector<T> u(n + 1, T(0)), v(m + 1, T(0)), minv(m + 1);
    vector<int> p(m + 1, 0), way(m + 1, 0);
    vector<bool> used(m + 1);
    for (int i = 1; i <= n; i++) {
        // 行 i から空いている列への最短路をポテンシャル付きの Dijkstra (密グラフ版) で探す
        p[0] = i;
        int j0 = 0;
        fill(minv.begin(), minv.end(), numeric_limits<T>::max());
        fill(used.begin(), used.end(), false);
        do {
            used[j0] = true;
            int i0 = p[j0], j1 = 0;
            T delta = numeric_limits<T>::max();
            for (int j = 1; j <= m; j++) {
                if (used[j]) continue;
                T cur = a[i0 - 1][j - 1] - u[i0] - v[j];
                if (cur < minv[j]) minv[j] = cur, way[j] = j0;
                if (minv[j] < delta) delta = minv[j], j1 = j;
            }
            for (int j = 0; j <= m; j++) {
                if (used[j]) u[p[j]] += delta, v[j] -= delta;
                else minv[j] -= delta;
            }
            j0 = j1;
        } while (p[j0] != 0);
        // 見つけた路に沿って割当を付け替える
        do {
            int j1 = way[j0];
            p[j0] = p[j1];
            j0 = j1;
        } while (j0 != 0);
    }
    vector<int> res(n);
    for (int j = 1; j <= m; j++) {
        if (p[j] != 0) res[p[j] - 1] = j - 1;
    }
    T cost = 0;
    for (int i = 0; i < n; i++) cost += a[i][res[i]];
    return {cost, res};
}
