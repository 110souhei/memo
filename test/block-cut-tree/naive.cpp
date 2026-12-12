// 頂点を 1 つずつ取り除いて連結性を調べる
// 自己ループでない 2 辺 e, f が同じ成分 ⇔ 元のグラフで連結で、どの頂点 v を取り除いても
// 「e, f の端点のうち v でないもの」がすべて連結 (= 2 辺を含む単純閉路がある、または同じ辺)
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<pair<int, int>> es;

// 頂点 skip を除いたときの成分番号 (skip は -1 番)
vector<int> comps(int skip) {
    vector<int> par(n);
    iota(par.begin(), par.end(), 0);
    function<int(int)> f = [&](int x) { return par[x] == x ? x : par[x] = f(par[x]); };
    for (auto [u, v] : es) {
        if (u == skip || v == skip) continue;
        par[f(u)] = f(v);
    }
    vector<int> c(n);
    for (int v = 0; v < n; v++) c[v] = v == skip ? -1 : f(v);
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
        vector<vector<int>> without(n);
        for (int v = 0; v < n; v++) without[v] = comps(v);
        auto all = comps(-1);
        auto same = [&](int i, int j) {
            if (all[es[i].first] != all[es[j].first]) return false;
            for (int v = 0; v < n; v++) {
                set<int> r;
                for (int x : {es[i].first, es[i].second, es[j].first, es[j].second}) {
                    if (x != v) r.insert(without[v][x]);
                }
                if (r.size() >= 2) return false;
            }
            return true;
        };
        vector<int> lab(m, -2);
        int k = 0;
        for (int i = 0; i < m; i++) {
            if (es[i].first == es[i].second) {
                lab[i] = -1;
                continue;
            }
            if (lab[i] != -2) continue;
            lab[i] = k;
            for (int j = i + 1; j < m; j++) {
                if (lab[j] == -2 && es[j].first != es[j].second && same(i, j)) lab[j] = k;
            }
            k++;
        }
        vector<int> deg(n, 0);
        for (auto [u, v] : es) if (u != v) deg[u]++, deg[v]++;
        int K = k;
        for (int v = 0; v < n; v++) if (deg[v] == 0) K++;
        printf("%d\n", K);
        for (int i = 0; i < m; i++) printf("%d ", lab[i]);
        printf("\nA:");
        int base = count(all);
        for (int v = 0; v < n; v++) {
            if (count(without[v]) > base - (deg[v] == 0 ? 1 : 0)) printf(" %d", v);
        }
        printf("\n");
    }
}
