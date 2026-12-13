#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/ternary-search.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;
    for (int t = 0; t < T; ++t) {
        int type;
        ll a, b, c, d, e;
        cin >> type >> a >> b >> c >> d >> e;
        if (type == 1) {
            ll lo, hi;
            cin >> lo >> hi;
            auto f = [&](ll x) -> ll {
                return a * (x - c) * (x - c) + b * llabs(x - d) + e;
            };
            ll ans = convex_argmin(lo, hi, f);
            printf("%lld\n", ans);
        } else { // type 2
            double lo, hi;
            cin >> lo >> hi;
            auto f = [&](double x) -> double {
                return a * (x - c) * (x - c) + b * fabs(x - d) + e;
            };
            double xopt = golden_section_min(lo, hi, f, 200);
            double fval = f(xopt);
            printf("%.15f\n", fval);
        }
    }
    return 0;
}
