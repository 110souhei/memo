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
        vector<vector<int>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v), g[v].push_back(u);
        }
        vector<ll> val(n);
        for (auto& x : val) cin >> x;
        vector<int> par(n, -1), dep(n, -1), ord;
        vector<int> st = {root};
        dep[root] = 0;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            ord.push_back(v);
            for (int to : g[v]) if (dep[to] < 0) dep[to] = dep[v] + 1, par[to] = v, st.push_back(to);
        }
        vector<ll> sub(val);
        for (int i = n - 1; i > 0; i--) sub[par[ord[i]]] += sub[ord[i]];
        while (q--) {
            int u, v, k;
            cin >> u >> v >> k;
            int a = u, b = v;
            ll vs = 0, es = 0;
            while (a != b) {
                if (dep[a] < dep[b]) swap(a, b);
                vs += val[a], es += val[a];
                a = par[a];
            }
            vs += val[a];
            int w = a, la = u;
            if (k < 0 || k > dep[u]) la = -1;
            else for (int i = 0; i < k; i++) la = par[la];
            printf("%d %d %d %lld %lld %lld\n", w, dep[u] + dep[v] - 2 * dep[w], la, vs, es, sub[u]);
        }
    }
}
