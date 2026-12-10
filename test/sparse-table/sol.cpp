#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/sparse-table.hpp"

// 区間の min, max, gcd
int main() {
    int n, q;
    cin >> n >> q;
    vector<ll> a(n);
    for (auto& x : a) cin >> x;
    SparseTable mn(a, [](ll x, ll y) { return min(x, y); });
    SparseTable mx(a, [](ll x, ll y) { return max(x, y); });
    SparseTable g(a, [](ll x, ll y) { return gcd(x, y); });
    while (q--) {
        int l, r;
        cin >> l >> r;
        printf("%lld %lld %lld\n", mn.query(l, r), mx.query(l, r), g.query(l, r));
    }
}
