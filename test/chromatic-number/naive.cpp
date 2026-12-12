// 愚直解: 頂点 0, 1, ... の順に色を全探索する (使った色の数 + 1 色目までを試す)。塗れなければ -1
#include <bits/stdc++.h>
using namespace std;

int n, best;
vector<vector<int>> adj;
vector<int> col;

void dfs(int v, int used) {
    if (v == n) {
        best = min(best, used);
        return;
    }
    for (int c = 0; c <= used && c < best; c++) {
        if (c == used && used + 1 >= best) break;
        bool ok = !adj[v][v];
        for (int u = 0; u < v; u++) if (adj[u][v] && col[u] == c) ok = false;
        if (!ok) continue;
        col[v] = c;
        dfs(v + 1, max(used, c + 1));
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int m;
        cin >> n >> m;
        adj.assign(n, vector<int>(n, 0));
        col.assign(n, -1);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            adj[u][v] = adj[v][u] = 1;
        }
        best = n + 1;
        dfs(0, 0);
        printf("%d\n", best > n ? -1 : best);
    }
}
