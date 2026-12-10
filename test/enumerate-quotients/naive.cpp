// i = 1, ..., n の n / i を順に見て、同じ値の連続をまとめる。平方根は二分探索 (__int128)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n;
        cin >> n;
        ll lo = 0, hi = 4000000000LL;
        while (hi - lo > 1) {
            ll m = (lo + hi) / 2;
            if ((__int128)m * m <= n) lo = m;
            else hi = m;
        }
        printf("%lld\n", lo);
        if (n > 100000) continue;
        vector<tuple<ll, ll, ll>> v;
        for (ll i = 1; i <= n; i++) {
            if (!v.empty() && get<0>(v.back()) == n / i) get<2>(v.back()) = i + 1;
            else v.emplace_back(n / i, i, i + 1);
        }
        printf("%d:", (int)v.size());
        for (auto [q, l, r] : v) printf(" %lld,%lld,%lld", q, l, r);
        printf("\n");
    }
}
