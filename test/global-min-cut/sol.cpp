#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/graph-template.hpp"
#include "../../Graph/global-min-cut.hpp"

// 出力: 最小カットの値 (N <= 1 なら 0)
// 返した集合が空でも全体でもないこと、その集合のカットの値が返した値と一致することを確かめ、だめなら BAD を出す
// 重みの和が int に収まるときは Graph<int> 版の値も比べる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<ll> g(n);
        Graph<int> gi(n);
        vector<tuple<int, int, ll>> es(m);
        ll sum = 0;
        for (auto& [u, v, w] : es) {
            cin >> u >> v >> w;
            g.add_edge(u, v, w);
            gi.add_edge(u, v, (int)w);
            sum += w;
        }
        auto [val, S] = global_min_cut(g);
        if (n <= 1) {
            if (val != 0 || !S.empty()) puts("BAD small");
        } else {
            vector<bool> in(n, false);
            bool ok = !S.empty() && (int)S.size() < n;
            for (int v : S) {
                if (v < 0 || v >= n || in[v]) ok = false;
                else in[v] = true;
            }
            if (!is_sorted(S.begin(), S.end())) ok = false;
            if (!ok) puts("BAD set");
            else {
                ll cut = 0;
                for (auto [u, v, w] : es) if (in[u] != in[v]) cut += w;
                if (cut != val) puts("BAD cut value");
            }
        }
        if (sum <= INT_MAX) {
            auto [vi, Si] = global_min_cut(gi);
            if (vi != val) puts("BAD int");
        }
        printf("%lld\n", val);
    }
}
