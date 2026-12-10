// 全頂点から BFS して、距離ごとに組を数える
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v), g[v].push_back(u);
        }
        vector<ll> ans(n, 0);
        for (int s = 0; s < n; s++) {
            vector<int> d(n, -1);
            queue<int> q;
            d[s] = 0, q.push(s);
            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (int u : g[v]) if (d[u] < 0) d[u] = d[v] + 1, q.push(u);
            }
            for (int t = s + 1; t < n; t++) if (d[t] > 0) ans[d[t]]++;
        }
        for (int k = 1; k < n; k++) printf("%lld ", ans[k]);
        printf("\n");
    }
}
