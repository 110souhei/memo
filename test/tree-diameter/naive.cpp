// 全頂点から DFS して全点対の距離を求める
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, root;
        cin >> n >> root;
        vector<vector<pair<int, ll>>> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll c;
            cin >> u >> v >> c;
            g[u].push_back({v, c});
            g[v].push_back({u, c});
        }
        vector<ll> ecc(n, 0);
        for (int s = 0; s < n; s++) {
            vector<ll> d(n, -1);
            d[s] = 0;
            vector<int> st = {s};
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (auto [to, c] : g[v]) if (d[to] < 0) d[to] = d[v] + c, st.push_back(to);
            }
            ecc[s] = *max_element(d.begin(), d.end());
        }
        ll D = *max_element(ecc.begin(), ecc.end()), R = *min_element(ecc.begin(), ecc.end());
        printf("%lld %lld\n", D, R);
        for (int v = 0; v < n; v++) if (ecc[v] == R) printf("%d ", v);
        printf("\n");
        for (ll e : ecc) printf("%lld ", e);
        printf("\n");
    }
}
