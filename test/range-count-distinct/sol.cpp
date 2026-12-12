#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/range-count-distinct.hpp"

// 出力: クエリごとに「オフライン種類数 オフライン重み和 オンライン種類数 (重みなしで作った版) オンライン種類数 オンライン重み和」
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n), w(n);
        rep(i, n) cin >> a[i];
        rep(i, n) cin >> w[i];
        vector<P> qs(q);
        rep(j, q) cin >> qs[j].first >> qs[j].second;
        vector<int> c1 = range_count_distinct(a, qs);
        vector<ll> s1 = range_distinct_sum(a, w, qs);
        const RangeCountDistinct<ll> rc(a);
        const RangeCountDistinct rcw(a, w);
        rep(j, q) {
            auto [l, r] = qs[j];
            printf("%d %lld %d %d %lld\n", c1[j], s1[j], rc.count(l, r), rcw.count(l, r), rcw.sum(l, r));
        }
    }
}
