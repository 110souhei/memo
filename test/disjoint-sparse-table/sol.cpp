#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/disjoint-sparse-table.hpp"

// 一次関数の合成 (l から順に適用、可換でない)、和、min
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<pair<ll, ll>> fs(n);
        vector<ll> c(n);
        rep(i, n) cin >> fs[i].first >> fs[i].second >> c[i];
        // x -> a x + b を適用してから x -> c x + d を適用する
        DisjointSparseTable comp(fs, [](pair<ll, ll> x, pair<ll, ll> y) {
            return pair<ll, ll>(y.first * x.first % mod, (y.first * x.second + y.second) % mod);
        });
        DisjointSparseTable sum(c, [](ll x, ll y) { return x + y; });
        DisjointSparseTable mn(c, [](ll x, ll y) { return min(x, y); });
        while (q--) {
            int l, r;
            cin >> l >> r;
            auto [a, b] = comp.query(l, r);
            printf("%lld %lld %lld %lld\n", a, b, sum.query(l, r), mn.query(l, r));
        }
    }
}
