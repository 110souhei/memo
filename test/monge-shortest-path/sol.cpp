#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/monge-shortest-path.hpp"

// 出力: 各頂点の最短距離 / 最短路の辺の数の最小値 / D = 1..N でちょうど D 本の最短距離
int main() {
    if (monge_shortest_path_tree(0, [](int, int) { return 0; }).dist != vector<ll>{0}) puts("BAD N=0");
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<ll>> w(n + 1, vector<ll>(n + 1, 0));
        ll wmax = 0;
        rep(i, n) for (int j = i + 1; j <= n; j++) cin >> w[i][j], wmax = max(wmax, llabs(w[i][j]));

        // i < j の辺だけを使い、i を出る辺を見た後に i へ入る辺を見ない (オンライン)
        vector<bool> used(n + 1, false);
        bool range = true, online = true;
        auto t = monge_shortest_path_tree(n, [&](int i, int j) {
            if (i < 0 || j > n || i >= j) {
                range = false;
                return 0LL;
            }
            used[i] = true;
            if (used[j]) online = false;
            return w[i][j];
        });
        if (!range) puts("BAD range");
        if (!online) puts("BAD online");
        rep(v, n + 1) {
            auto p = t.path(v);
            ll sum = 0;
            bool ok = p[0] == 0 && p.back() == v && (int)p.size() == t.cnt[v] + 1;
            rep(i, (int)p.size() - 1) {
                ok &= p[i] < p[i + 1];
                if (ok) sum += w[p[i]][p[i + 1]];
            }
            if (!ok || sum != t.dist[v]) puts("BAD path");
        }
        for (ll x : t.dist) printf("%lld ", x);
        puts("");
        for (int x : t.cnt) printf("%d ", x);
        puts("");
        for (int D = 1; D <= n; D++) {
            ll res = monge_d_edge_shortest_path(n, D, [&](int i, int j) {
                if (i < 0 || j > n || i >= j) {
                    range = false;
                    return 0LL;
                }
                return w[i][j];
            });
            printf("%lld ", res);
            // int を返す関数でも long long で計算する
            if (wmax <= INT_MAX && res != monge_d_edge_shortest_path(n, D, [&](int i, int j) { return (int)w[i][j]; })) puts("BAD int");
        }
        puts("");
        if (!range) puts("BAD range (D edges)");
    }
}
