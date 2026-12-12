// 愚直解: 2 本以下の辺の組をすべて取り除いてみて、いつも同じ連結成分に残る頂点の組をまとめる
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> es(m);
        for (auto& [u, v] : es) cin >> u >> v;
        vector<vector<char>> same(n, vector<char>(n, 1));
        // 辺 a, b を除く。a = m は「除かない」、a = b は 1 本だけ除く
        for (int a = 0; a <= m; a++) {
            for (int b = a; b <= m; b++) {
                vector<int> id(n);
                iota(id.begin(), id.end(), 0);
                for (int i = 0; i < m; i++) {
                    if (i == a || i == b) continue;
                    int x = id[es[i].first], y = id[es[i].second];
                    if (x == y) continue;
                    for (auto& c : id) if (c == x) c = y;
                }
                for (int u = 0; u < n; u++) {
                    for (int v = 0; v < n; v++) if (id[u] != id[v]) same[u][v] = 0;
                }
            }
        }
        vector<vector<int>> groups;
        vector<char> used(n, 0);
        for (int u = 0; u < n; u++) {
            if (used[u]) continue;
            groups.emplace_back();
            for (int v = 0; v < n; v++) if (same[u][v]) used[v] = 1, groups.back().push_back(v);
        }
        printf("%d\n", (int)groups.size());
        for (auto& gr : groups) {
            for (int v : gr) printf("%d ", v);
            puts("");
        }
    }
}
