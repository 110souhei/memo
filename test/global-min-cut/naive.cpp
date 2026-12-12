// 頂点 0 を含む側の集合 S (全体以外) を全部試し、S をまたぐ辺の重みの和の最小値を出す。N <= 1 なら 0
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<int> us(m), vs(m);
        vector<ll> ws(m);
        for (int i = 0; i < m; i++) cin >> us[i] >> vs[i] >> ws[i];
        if (n <= 1) {
            puts("0");
            continue;
        }
        ll best = LLONG_MAX;
        for (int s = 1; s < (1 << n) - 1; s += 2) {
            ll cut = 0;
            for (int i = 0; i < m; i++) {
                if ((s >> us[i] & 1) != (s >> vs[i] & 1)) cut += ws[i];
            }
            best = min(best, cut);
        }
        printf("%lld\n", best);
    }
}
