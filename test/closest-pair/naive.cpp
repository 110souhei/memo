// 全ての組を調べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<pair<ll, ll>> p(n);
        for (auto& [x, y] : p) cin >> x >> y;
        ll best = LLONG_MAX;
        for (int i = 0; i < n; i++) for (int j = i + 1; j < n; j++) {
            ll dx = p[i].first - p[j].first, dy = p[i].second - p[j].second;
            best = min(best, dx * dx + dy * dy);
        }
        printf("%lld\n", best);
    }
}
