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
#include "../../Graph/rerooting.hpp"

// 各頂点について: いちばん遠い頂点までの距離 / 全頂点への距離の和 / その頂点を根にした部分木の数え上げ
// (EDPC V と同じ: 各頂点を黒く塗る塗り方のうち黒が連結で根を含むもの、mod 10^9+7)
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        Graph<ll> g(n);
        for (int i = 0; i < n - 1; i++) {
            int u, v;
            ll w;
            cin >> u >> v >> w;
            g.add_edge(u, v, w);
        }
        auto far = rerooting(g, 0LL, [](ll a, ll b) { return max(a, b); },
                             [](ll x, const Edge<ll>& e) { return x + e.cost; },
                             [](ll x, int) { return x; });
        using S = pair<ll, ll>;  // {頂点数, 距離の和}
        auto ds = rerooting(g, S{0, 0}, [](S a, S b) { return S{a.first + b.first, a.second + b.second}; },
                            [](S x, const Edge<ll>& e) { return S{x.first, x.second + x.first * e.cost}; },
                            [](S x, int) { return S{x.first + 1, x.second}; });
        const ll M = 1000000007;
        auto cnt = rerooting(g, 1LL, [&](ll a, ll b) { return a * b % M; },
                             [&](ll x, const Edge<ll>&) { return (x + 1) % M; },
                             [](ll x, int) { return x; });
        for (int v = 0; v < n; v++) printf("%lld %lld %lld\n", far[v], ds[v].second, cnt[v]);
    }
}
