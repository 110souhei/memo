// 各頂点を根にして木 DP をやり直す (O(N^2))
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll M = 1000000007;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<pair<int, ll>>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll w;
            cin >> u >> v >> w;
            g[u].push_back({v, w}), g[v].push_back({u, w});
        }
        for (int r = 0; r < n; r++) {
            vector<int> par(n, -1), ord;
            vector<ll> d(n, 0);
            vector<bool> vis(n, false);
            vector<int> st = {r};
            vis[r] = true;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                ord.push_back(v);
                for (auto [to, w] : g[v]) if (!vis[to]) vis[to] = true, par[to] = v, d[to] = d[v] + w, st.push_back(to);
            }
            ll far = 0, sum = 0;
            for (int v = 0; v < n; v++) far = max(far, d[v]), sum += d[v];
            vector<ll> c(n, 1);
            for (int i = n - 1; i > 0; i--) c[par[ord[i]]] = c[par[ord[i]]] * (c[ord[i]] + 1) % M;
            printf("%lld %lld %lld\n", far, sum, c[r]);
        }
    }
}
