// クエリのたびに、その時点の辺の多重集合と頂点の値から BFS で連結成分を作り直して答える
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<long long> a(n);
        for (auto& x : a) cin >> x;
        multiset<pair<int, int>> es;
        // 成分の番号 comp[v] と成分の数を返す
        auto build = [&](vector<int>& comp) {
            vector<vector<int>> g(n);
            for (auto [u, v] : es) g[u].push_back(v), g[v].push_back(u);
            comp.assign(n, -1);
            int c = 0;
            for (int s = 0; s < n; s++) {
                if (comp[s] >= 0) continue;
                queue<int> que;
                que.push(s);
                comp[s] = c;
                while (!que.empty()) {
                    int v = que.front();
                    que.pop();
                    for (int w : g[v]) if (comp[w] < 0) comp[w] = c, que.push(w);
                }
                c++;
            }
            return c;
        };
        vector<int> comp;
        for (int i = 0; i < q; i++) {
            int t;
            cin >> t;
            if (t == 0 || t == 1) {
                int u, v;
                cin >> u >> v;
                if (u > v) swap(u, v);
                if (t == 0) es.insert({u, v});
                else es.erase(es.find({u, v}));
            } else if (t == 2) {
                int v;
                long long x;
                cin >> v >> x;
                a[v] += x;
            } else if (t == 3) {
                int v;
                cin >> v;
                build(comp);
                long long s = 0;
                for (int w = 0; w < n; w++) if (comp[w] == comp[v]) s += a[w];
                printf("%lld\n", s);
            } else if (t == 4) {
                int u, v;
                cin >> u >> v;
                build(comp);
                printf("%d\n", comp[u] == comp[v] ? 1 : 0);
            } else if (t == 5) {
                printf("%d\n", build(comp));
            } else {
                int v;
                cin >> v;
                build(comp);
                printf("%d\n", (int)count(comp.begin(), comp.end(), comp[v]));
            }
        }
        puts("-");
    }
}
