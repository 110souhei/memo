// 辺の集合を持ち、毎回 BFS でパス・連結性・根からの親を求める
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MD = 998244353;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m, q;
        scanf("%d %d %d", &n, &m, &q);
        vector<ll> a(n), b(n);
        for (int i = 0; i < n; i++) scanf("%lld %lld", &a[i], &b[i]);
        vector<set<int>> adj(n);
        auto add = [&](int u, int v) { adj[u].insert(v), adj[v].insert(u); };
        for (int i = 0; i < m; i++) {
            int u, v;
            scanf("%d %d", &u, &v);
            add(u, v);
        }
        // s からの BFS。par: 親 (s は -1)、dist: 距離 (届かなければ -1)
        vector<int> par(n), dist(n);
        auto bfs = [&](int s) {
            fill(par.begin(), par.end(), -1);
            fill(dist.begin(), dist.end(), -1);
            queue<int> qu;
            qu.push(s);
            dist[s] = 0;
            while (!qu.empty()) {
                int x = qu.front();
                qu.pop();
                for (int y : adj[x]) if (dist[y] < 0) dist[y] = dist[x] + 1, par[y] = x, qu.push(y);
            }
        };
        while (q--) {
            char c;
            scanf(" %c", &c);
            if (c == 'l') {
                int u, v;
                scanf("%d %d", &u, &v);
                add(u, v);
            } else if (c == 'c') {
                int u, v;
                scanf("%d %d", &u, &v);
                adj[u].erase(v), adj[v].erase(u);
            } else if (c == 's') {
                int v;
                scanf("%d", &v);
                scanf("%lld %lld", &a[v], &b[v]);
            } else if (c == 'g') {
                int v;
                scanf("%d", &v);
                printf("%lld %lld %lld\n", 10 * a[v] + b[v], a[v], b[v]);
            } else if (c == 'p') {
                int u, v;
                scanf("%d %d", &u, &v);
                bfs(u);
                vector<int> path;
                for (int x = v; x != -1; x = par[x]) path.push_back(x);
                reverse(path.begin(), path.end());   // u から v
                ll s = 0, A = 1, B = 0;
                for (int x : path) {
                    s += 10 * a[x] + b[x];
                    A = A * a[x] % MD, B = (a[x] * B + b[x]) % MD;
                }
                printf("%lld %lld %lld\n", s, A, B);
            } else if (c == 'q') {
                int u, v;
                scanf("%d %d", &u, &v);
                bfs(u);
                int r = dist[v] >= 0;
                printf("%d %d\n", r, r);
            } else if (c == 'a') {
                int u, v, r;
                scanf("%d %d %d", &u, &v, &r);
                bfs(r);
                int res = -1;
                if (dist[u] >= 0 && dist[v] >= 0) {
                    while (dist[u] > dist[v]) u = par[u];
                    while (dist[v] > dist[u]) v = par[v];
                    while (u != v) u = par[u], v = par[v];
                    res = u;
                }
                printf("%d %d\n", res, res);
            } else {
                int v;
                scanf("%d", &v);
            }
        }
    }
}
