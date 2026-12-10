// 親をたどって素朴に求める
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root, q;
        cin >> n >> root >> q;
        vector<vector<pair<int, ll>>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll c;
            cin >> u >> v >> c;
            g[u].push_back({v, c});
            g[v].push_back({u, c});
        }
        vector<int> par(n, -1), dep(n, -1);
        vector<ll> dist(n, 0);
        vector<int> st = {root};
        dep[root] = 0;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto [to, c] : g[v]) if (dep[to] < 0) dep[to] = dep[v] + 1, dist[to] = dist[v] + c, par[to] = v, st.push_back(to);
        }
        while (q--) {
            int u, v, k;
            cin >> u >> v >> k;
            // u から根までの列と v から根までの列
            vector<int> pu, pv;
            for (int x = u; x != -1; x = par[x]) pu.push_back(x);
            for (int x = v; x != -1; x = par[x]) pv.push_back(x);
            set<int> su(pu.begin(), pu.end());
            int w = v;
            while (!su.count(w)) w = par[w];
            // u→w→v の頂点列
            vector<int> path;
            for (int x = u; x != w; x = par[x]) path.push_back(x);
            path.push_back(w);
            vector<int> tail;
            for (int x = v; x != w; x = par[x]) tail.push_back(x);
            path.insert(path.end(), tail.rbegin(), tail.rend());
            int la = (k >= 0 && k < (int)pu.size()) ? pu[k] : -1;
            int jp = (k >= 0 && k < (int)path.size()) ? path[k] : -1;
            printf("%d %d %lld %d %d\n", w, (int)path.size() - 1, dist[u] + dist[v] - 2 * dist[w], la, jp);
        }
    }
}
