// 辺の本数ごとの DP。d_L[v] = s から v への辺 L 本以下の歩道の最小コスト
// 負閉路の影響を受ける頂点は、d_{2n}[u] < d_{n-1}[u] となる u から行ける頂点
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MX = numeric_limits<ll>::max();

vector<ll> walk(int n, const vector<array<ll, 3>>& es, int s, int L) {
    vector<ll> d(n, MX);
    d[s] = 0;
    for (int i = 0; i < L; i++) {
        auto nd = d;
        for (auto& e : es) if (d[e[0]] != MX) nd[e[1]] = min(nd[e[1]], d[e[0]] + e[2]);
        d = nd;
    }
    return d;
}

void print(const vector<ll>& d) {
    for (ll x : d) {
        if (x == MX) printf("INF ");
        else if (x == numeric_limits<ll>::lowest()) printf("-INF ");
        else printf("%lld ", x);
    }
    printf("\n");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, neg, directed;
        cin >> n >> m >> s >> neg >> directed;
        vector<array<ll, 3>> es;
        for (int i = 0; i < m; i++) {
            ll u, v, w;
            cin >> u >> v >> w;
            u--, v--;
            es.push_back({u, v, w});
            if (!directed) es.push_back({v, u, w});
        }
        auto d = walk(n, es, s, max(0, n - 1));
        if (!neg) {
            print(d);
            for (int i = 0; i < n; i++) print(walk(n, es, i, max(0, n - 1)));
        }
        // d_{2n}[v] < d_{n-1}[v] なら v は s から行ける負閉路から行ける。そこから行ける頂点はすべて -INF
        auto far = walk(n, es, s, 2 * n);
        vector<bool> bad(n, false);
        for (int v = 0; v < n; v++) bad[v] = far[v] < d[v];
        for (int it = 0; it < n; it++)
            for (auto& e : es) if (bad[e[0]]) bad[e[1]] = true;
        for (int v = 0; v < n; v++) if (bad[v]) d[v] = numeric_limits<ll>::lowest();
        print(d);
    }
}
