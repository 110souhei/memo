#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/cumulative-sum-2d.hpp"

int main() {
    int h, w;
    cin >> h >> w;
    vector<vector<ll>> a(h, vector<ll>(w));
    for (auto& row : a) for (auto& x : row) cin >> x;
    CumulativeSum2D<ll> cs(a);
    // add + build で作っても同じになることも確かめる
    CumulativeSum2D<ll> cs2(h, w);
    for (int i = 0; i < h; i++) for (int j = 0; j < w; j++) cs2.add(i, j, a[i][j]);
    cs2.build();
    int q;
    cin >> q;
    while (q--) {
        int i1, j1, i2, j2;
        cin >> i1 >> j1 >> i2 >> j2;
        ll x = cs.sum(i1, j1, i2, j2);
        if (x != cs2.sum(i1, j1, i2, j2)) { puts("add/build mismatch"); return 0; }
        printf("%lld\n", x);
    }
    int k;
    cin >> k;
    Imos2D<ll> im(h, w);
    while (k--) {
        int i1, j1, i2, j2;
        ll x;
        cin >> i1 >> j1 >> i2 >> j2 >> x;
        im.add(i1, j1, i2, j2, x);
    }
    for (auto& row : im.build()) {
        for (ll x : row) printf("%lld ", x);
        printf("\n");
    }
}
