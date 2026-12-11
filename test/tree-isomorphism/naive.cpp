// 愚直解: 部分木の正規形の文字列 (子の正規形をソートして括弧でつなぐ) で同型を判定する
// 根なし木は全頂点を根にした正規形の最小値、中心は全頂点から BFS した離心数の最小で求める
#include <bits/stdc++.h>
using namespace std;

vector<vector<int>> adj;

string canon(int v, int p) {
    vector<string> cs;
    for (int u : adj[v]) if (u != p) cs.push_back(canon(u, v));
    sort(cs.begin(), cs.end());
    string s = "(";
    for (auto& c : cs) s += c;
    return s + ")";
}

template <class X>
vector<int> normalize(const vector<X>& a) {
    map<X, int> mp;
    vector<int> res;
    for (auto& x : a) {
        if (!mp.count(x)) {
            int s = mp.size();
            mp[x] = s;
        }
        res.push_back(mp[x]);
    }
    return res;
}

void print(const vector<int>& a) {
    for (int i = 0; i < (int)a.size(); i++) printf("%d%c", a[i], i + 1 == (int)a.size() ? '\n' : ' ');
    if (a.empty()) puts("");
}

// 根付き: 各頂点の部分木の正規形
vector<string> subtree_canon(int n, int r) {
    vector<int> par(n, -1), st = {r};
    vector<bool> vis(n, false);
    vis[r] = true;
    while (!st.empty()) {
        int v = st.back();
        st.pop_back();
        for (int u : adj[v]) if (!vis[u]) vis[u] = true, par[u] = v, st.push_back(u);
    }
    vector<string> res(n);
    for (int v = 0; v < n; v++) res[v] = canon(v, par[v]);
    return res;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int K;
        cin >> K;
        vector<vector<vector<int>>> adjs(K);
        vector<int> roots(K), ns(K);
        for (int k = 0; k < K; k++) {
            cin >> ns[k] >> roots[k];
            adjs[k].assign(ns[k], {});
            for (int i = 0; i < ns[k] - 1; i++) {
                int u, v;
                cin >> u >> v;
                adjs[k][u].push_back(v), adjs[k][v].push_back(u);
            }
        }
        vector<string> all, rootc(K), unc(K);
        vector<int> fresh;
        vector<vector<int>> cen(K);
        for (int k = 0; k < K; k++) {
            adj = adjs[k];
            int n = ns[k];
            auto c = subtree_canon(n, roots[k]);
            for (auto& s : c) all.push_back(s);
            fresh.push_back(set<string>(c.begin(), c.end()).size());
            rootc[k] = c[roots[k]];
            unc[k] = canon(0, -1);
            for (int r = 0; r < n; r++) unc[k] = min(unc[k], canon(r, -1));
            vector<int> ecc(n);
            for (int s = 0; s < n; s++) {
                vector<int> d(n, -1);
                queue<int> q;
                d[s] = 0, q.push(s);
                while (!q.empty()) {
                    int v = q.front();
                    q.pop();
                    for (int u : adj[v]) if (d[u] < 0) d[u] = d[v] + 1, q.push(u);
                }
                ecc[s] = *max_element(d.begin(), d.end());
            }
            int m = *min_element(ecc.begin(), ecc.end());
            for (int v = 0; v < n; v++) if (ecc[v] == m) cen[k].push_back(v);
        }
        printf("%d\n", (int)set<string>(all.begin(), all.end()).size());
        print(normalize(all));
        print(fresh);
        for (int k = 0; k < K; k++) {
            for (int x : cen[k]) printf("%d,", x);
            printf("%c", k + 1 == K ? '\n' : ' ');
        }
        print(normalize(unc));
        string s1, s2;
        for (int i = 0; i < K; i++) for (int j = i + 1; j < K; j++) {
            s1 += '0' + (rootc[i] == rootc[j]);
            s2 += '0' + (unc[i] == unc[j]);
        }
        printf("%s / %s\n", s1.c_str(), s2.c_str());
    }
}
