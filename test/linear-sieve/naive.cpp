// すべての a_i を素因数分解する．試し割り法で最も単純に実装する
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int T;
    if (!(cin >> T)) return 0;

    for (int t = 0; t < T; ++t) {
        long long n;
        if (!(cin >> n)) break;          // big mode: no further data
        int q;
        if (!(cin >> q)) break;          // no queries in this case
        for (int i = 0; i < q; ++i) {
            long long x;
            cin >> x;
            vector<pair<long long, long long>> fac;
            long long rem = x;
            for (long long p = 2; p * p <= rem; ++p) {
                if (rem % p == 0) {
                    long long cnt = 0;
                    while (rem % p == 0) {
                        rem /= p;
                        ++cnt;
                    }
                    fac.emplace_back(p, cnt);
                }
            }
            if (rem > 1) fac.emplace_back(rem, 1);
            cout << fac.size();
            for (auto [p, e] : fac) cout << ' ' << p << ' ' << e;
            cout << '\n';
        }
    }
    return 0;
}
