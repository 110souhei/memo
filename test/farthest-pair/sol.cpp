#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/farthest-pair.hpp"

// 出力: 距離の 2 乗。返した番号の 2 点の距離がそれと一致するかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<ll, ll>> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        auto [d, i, j] = farthest_pair(p);
        if (n <= 1) {
            if (i != n - 1 || j != n - 1) puts("BAD index");
        } else if (i == j || i < 0 || j < 0 || i >= n || j >= n) puts("BAD index");
        else {
            ll dx = p[i].first - p[j].first, dy = p[i].second - p[j].second;
            if (dx * dx + dy * dy != d) puts("BAD pair");
        }
        printf("%lld\n", d);
    }
}
