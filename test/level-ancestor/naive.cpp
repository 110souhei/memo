// 親を 1 つずつたどって素朴に求める
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, root, m, dir, q;
        scanf("%d %d %d %d %d", &n, &root, &m, &dir, &q);
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            g[u].push_back(v);
            if (!dir) g[v].push_back(u);
        }
        vector<int> par(n, -1), st;
        vector<bool> vis(n, false);
        if (n > 0) st.push_back(root), vis[root] = true;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (int to : g[v]) if (!vis[to]) vis[to] = true, par[to] = v, st.push_back(to);
        }
        while (q--) {
            int u, v, k;
            scanf("%d %d %d", &u, &v, &k);
            int la = -1, lca = -1, dist = -1, jump = -1;
            if (vis[u] && k >= 0) {
                la = u;
                for (int i = 0; i < k && la >= 0; i++) la = par[la];
            }
            if (vis[u] && vis[v]) {
                // u の祖先に印をつけて、v から最初の印まで上がる
                vector<bool> mark(n, false);
                for (int x = u; x >= 0; x = par[x]) mark[x] = true;
                vector<int> path, tail;
                for (lca = v; !mark[lca]; lca = par[lca]) tail.push_back(lca);
                for (int x = u; x != lca; x = par[x]) path.push_back(x);
                path.push_back(lca);
                path.insert(path.end(), tail.rbegin(), tail.rend());
                dist = (int)path.size() - 1;
                if (0 <= k && k <= dist) jump = path[k];
            }
            printf("%d %d %d %d\n", la, lca, dist, jump);
        }
    }
}
