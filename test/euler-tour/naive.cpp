// 再帰の DFS で同じ順に辺をたどって求める。祖先かどうかは親をたどって調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int n, m, root;
vector<vector<pair<int, ll>>> g;
vector<int> in, out, par, depth, order_;
vector<ll> dist;

void dfs(int v) {
    in[v] = order_.size();
    order_.push_back(v);
    for (auto [to, w] : g[v]) {
        if (in[to] != -1) continue;
        par[to] = v, depth[to] = depth[v] + 1, dist[to] = dist[v] + w;
        dfs(to);
    }
    out[v] = order_.size();
}

int main() {
    cin >> n >> m >> root;
    g.resize(n);
    for (int i = 0; i < m; i++) {
        int u, v;
        ll w;
        cin >> u >> v >> w;
        g[u].push_back({v, w});
        g[v].push_back({u, w});
    }
    in.assign(n, -1), out.assign(n, -1), par.assign(n, -1), depth.assign(n, 0), dist.assign(n, 0);
    dfs(root);
    for (auto* v : {&in, &out, &par, &depth}) {
        for (int x : *v) printf("%d ", x);
        printf("\n");
    }
    for (ll x : dist) printf("%lld ", x);
    printf("\n");
    for (int x : order_) printf("%d ", x);
    printf("\n");
    for (int u = 0; u < n; u++) {
        for (int v = 0; v < n; v++) {
            bool anc = false;
            for (int x = v; x != -1; x = par[x]) anc |= x == u;
            if (in[u] == -1 || in[v] == -1) anc = false;
            printf("%d", (int)anc);
        }
        printf("\n");
    }
}
