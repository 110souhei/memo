#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/manhattan-mst.hpp"

// 出力: 最小全域木の重みの合計
// 候補の辺と全域木の辺の重みが距離と合うか、全域木が N - 1 本で連結か、合計が合うかを確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<ll, ll>> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        auto dist = [&](int u, int v) { return abs(p[u].first - p[v].first) + abs(p[u].second - p[v].second); };
        auto cand = manhattan_mst_candidates(p);
        if ((int)cand.size() > 4 * n) puts("BAD candidates size");
        for (auto [w, u, v] : cand) {
            if (u < 0 || u >= n || v < 0 || v >= n || u == v || w != dist(u, v)) puts("BAD candidate");
        }
        auto [cost, es] = manhattan_mst(p);
        if ((int)es.size() != max(n - 1, 0)) puts("BAD edges size");
        vector<int> par(n);
        iota(par.begin(), par.end(), 0);
        auto find = [&](int x) {
            while (par[x] != x) x = par[x] = par[par[x]];
            return x;
        };
        ll sum = 0;
        int comp = n;
        for (auto [w, u, v] : es) {
            if (u < 0 || u >= n || v < 0 || v >= n || w != dist(u, v)) {
                puts("BAD edge");
                continue;
            }
            sum += w;
            int a = find(u), b = find(v);
            if (a != b) par[a] = b, comp--;
        }
        if (n > 0 && comp != 1) puts("BAD not connected");
        if (sum != cost) puts("BAD cost");
        printf("%lld\n", cost);
    }
}
