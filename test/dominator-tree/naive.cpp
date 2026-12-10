// d が v を支配する ⇔ d を除くと root から v に行けない。
// idom(v) は v 以外の支配点のうち、他の全ての支配点に支配されるもの (= 支配点の数が最も多いもの)
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, root;
        cin >> n >> m >> root;
        vector<vector<int>> g(n);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            g[u].push_back(v);
        }
        auto reach = [&](int removed) {
            vector<bool> r(n, false);
            if (removed == root) return r;
            vector<int> st = {root};
            r[root] = true;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (int u : g[v]) if (u != removed && !r[u]) r[u] = true, st.push_back(u);
            }
            return r;
        };
        auto base = reach(-1);
        // dom[v][d]: d が v を支配する
        vector<vector<bool>> dom(n, vector<bool>(n, false));
        for (int d = 0; d < n; d++) {
            auto r = reach(d);
            for (int v = 0; v < n; v++) if (base[v] && (v == d || !r[v])) dom[v][d] = true;
        }
        vector<int> cnt(n, 0);
        for (int v = 0; v < n; v++) for (int d = 0; d < n; d++) cnt[v] += dom[v][d];
        for (int v = 0; v < n; v++) {
            int ans = -1;
            if (v == root) ans = root;
            else if (base[v]) {
                for (int d = 0; d < n; d++) if (d != v && dom[v][d] && (ans < 0 || cnt[d] > cnt[ans])) ans = d;
            }
            printf("%d ", ans);
        }
        printf("\n");
    }
}
