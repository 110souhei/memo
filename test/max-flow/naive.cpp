// 最大流 = 最小カット。s を含み t を含まない頂点集合を全部試す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t;
        ll L;
        cin >> n >> m >> s >> t >> L;
        vector<array<ll, 3>> es(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2];
        ll best = LLONG_MAX;
        for (int S = 0; S < (1 << n); S++) {
            if (!(S >> s & 1) || (S >> t & 1)) continue;
            ll c = 0;
            for (auto& e : es) if ((S >> e[0] & 1) && !(S >> e[1] & 1)) c += e[2];
            best = min(best, c);
        }
        printf("%lld %lld\n", min(L, best), best);
    }
}
