// 辺 / 頂点を 1 つずつ消して連結成分を数える
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<pair<int, int>> es;

// 辺 skipE と頂点 skipV を除いたときの成分番号 (skipV は -1 番)
vector<int> comps(int skipE, int skipV) {
    vector<int> par(n);
    iota(par.begin(), par.end(), 0);
    function<int(int)> f = [&](int x) { return par[x] == x ? x : par[x] = f(par[x]); };
    for (int i = 0; i < m; i++) {
        if (i == skipE) continue;
        auto [u, v] = es[i];
        if (u == skipV || v == skipV) continue;
        par[f(u)] = f(v);
    }
    vector<int> c(n);
    for (int v = 0; v < n; v++) c[v] = v == skipV ? -1 : f(v);
    return c;
}

int count(const vector<int>& c) {
    set<int> s;
    for (int x : c) if (x >= 0) s.insert(x);
    return s.size();
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        es.assign(m, {});
        for (auto& [u, v] : es) cin >> u >> v;
        int base = count(comps(-1, -1));
        printf("B:");
        for (int i = 0; i < m; i++) if (count(comps(i, -1)) > base) printf(" %d", i);
        printf(" A:");
        for (int v = 0; v < n; v++) {
            bool lonely = true;
            for (auto [a, b] : es) if ((a == v && b != v) || (b == v && a != v)) lonely = false;
            if (count(comps(-1, v)) > base - (lonely ? 1 : 0)) printf(" %d", v);
        }
        // u と v が同じ二重辺連結成分 ⇔ どの辺を 1 本消しても連結
        vector<vector<int>> without(m);
        for (int i = 0; i < m; i++) without[i] = comps(i, -1);
        auto all = comps(-1, -1);
        vector<int> lab(n, -1);
        int k = 0;
        printf(" C:");
        for (int v = 0; v < n; v++) {
            if (lab[v] < 0) {
                lab[v] = k;
                for (int u = v + 1; u < n; u++) {
                    bool same = all[u] == all[v];
                    for (int i = 0; i < m && same; i++) if (without[i][u] != without[i][v]) same = false;
                    if (same && lab[u] < 0) lab[u] = k;
                }
                k++;
            }
            printf(" %d", lab[v]);
        }
        printf("\n");
    }
}
