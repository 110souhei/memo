#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/li-chao-tree.hpp"

int main() {
    int k, q;
    cin >> k;
    vector<ll> xs(k);
    for (auto& x : xs) cin >> x;
    LiChaoTree<ll> lc(xs);
    cin >> q;
    while (q--) {
        int t;
        cin >> t;
        if (t == 0) {
            ll a, b;
            cin >> a >> b;
            lc.add_line(a, b);
        } else if (t == 1) {
            ll a, b, l, r;
            cin >> a >> b >> l >> r;
            lc.add_segment(a, b, l, r);
        } else {
            ll x;
            cin >> x;
            ll v = lc.query(x);
            if (v == numeric_limits<ll>::max()) puts("INF");
            else printf("%lld\n", v);
        }
    }
}
