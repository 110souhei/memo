#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/knuth-optimization.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int N;
        cin >> N;
        vector<ll> a(N);
        for (int i = 0; i < N; ++i) cin >> a[i];
        vector<ll> pref(N+1, 0);
        for (int i = 0; i < N; ++i) pref[i+1] = pref[i] + a[i];
        ll ans = knuth_dp(N, [&](int i, int j)->ll { return pref[j] - pref[i]; });
        cout << ans << "\n";
    }
    return 0;
}
