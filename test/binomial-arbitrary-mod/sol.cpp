#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/binomial-arbitrary-mod.hpp"

// 出力: C(n, k) mod m。愚直解で求められない大きさ (n > 10^5 かつ min(k, n-k) > 100) は "-" とし、
// C(n, k) = C(n-1, k-1) + C(n-1, k) と C(n, k) = C(n, n-k) だけ中で確かめて、だめなら BAD を出す
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int m, q;
        scanf("%d %d", &m, &q);
        vector<pair<ll, ll>> qs(q);
        ll mx = 0;
        for (auto& [n, k] : qs) scanf("%lld %lld", &n, &k), mx = max(mx, n);
        // m が大きいときは max_n を渡した方だけ、n が大きいときは渡さない方だけを使う
        bool full = m <= 1000000, lim = mx <= 100000;
        BinomialArbitraryMod a(full ? m : 1), b(lim ? m : 1, mx);
        for (auto [n, k] : qs) {
            int c = full ? a.C(n, k) : b.C(n, k);
            if (c < 0 || c >= m) puts("BAD range");
            if (lim && b.C(n, k) != c) puts("BAD max_n");
            if (full) {
                if (a.C(n, n - k) != c) puts("BAD symmetry");
                if (n > 0 && (a.C(n - 1, k - 1) + a.C(n - 1, k)) % m != c) puts("BAD pascal");
            }
            if (n > 100000 && min(k, n - k) > 100) puts("-");
            else printf("%d\n", c);
        }
    }
}
