#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/crt.hpp"

int main() {
    int t;
    cin >> t;
    while (t--) {
        int k;
        cin >> k;
        vector<ll> r(k), m(k);
        for (int i = 0; i < k; i++) cin >> r[i] >> m[i];
        auto [y, z] = crt(r, m);
        if (z == -1) puts("-1");
        else printf("%lld %lld\n", y, z);
    }
    // 大きい法どうしでオーバーフローしないかの確認 (答えは手計算で確かめられる形にしてある)
    {
        ll p = 1000000007, q = 998244353, a = 123456789, b = 987654321 % q;
        auto [y, z] = crt({a, b}, {p, q});
        if (z != p * q || y % p != a || y % q != b) puts("big case NG");
        auto [y2, z2] = crt({5, 5}, {2000000000LL * 3, 3000000000LL * 2});  // 同じ法 6e9
        if (z2 != 6000000000LL || y2 != 5) puts("same mod NG");
        auto [y3, z3] = crt({1, 2}, {1000000000000LL, 2000000000000LL});  // 1 と 2 は両立しない
        if (z3 != -1) puts("no solution NG");
    }
}
