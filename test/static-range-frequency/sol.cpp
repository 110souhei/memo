#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/static-range-frequency.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        RangeFrequency<ll> rs(a);
        for (int i = 0; i < q; ++i) {
            int l, r;
            ll x;
            cin >> l >> r >> x;
            int cnt = rs.count(l, r, x);
            cout << cnt << "\n";
        }
    }
    return 0;
}
