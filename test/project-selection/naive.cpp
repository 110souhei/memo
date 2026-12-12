// 2^N 通りの割り当てをすべて試す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        vector<vector<ll>> terms(M);
        for (auto& t : terms) {
            int ty;
            cin >> ty;
            int len = vector<int>{1, 3, 6, 2, 2, 11, 3}[ty];
            t.resize(len + 1);
            t[0] = ty;
            for (int k = 1; k <= len; k++) cin >> t[k];
        }
        bool found = false;
        ll best = 0;
        for (int mask = 0; mask < (1 << N); mask++) {
            auto x = [&](ll i) { return (int)(mask >> i & 1); };
            ll c = 0;
            bool ok = true;
            for (auto& t : terms) {
                int ty = t[0];
                if (ty == 0) c += t[1];
                if (ty == 1) c += x(t[1]) ? t[3] : t[2];
                if (ty == 2) c += t[3 + 2 * x(t[1]) + x(t[2])];
                if (ty == 3 && x(t[1]) && !x(t[2])) ok = false;
                if (ty == 4 && x(t[1]) != t[2]) ok = false;
                if (ty == 5) c += t[4 + 4 * x(t[1]) + 2 * x(t[2]) + x(t[3])];
                if (ty == 6 && !x(t[1]) && x(t[2])) c += t[3];
            }
            if (ok && (!found || c < best)) best = c, found = true;
        }
        if (found) printf("%lld\n", best);
        else puts("INF");
    }
}
