// パターンごとに全位置で比べる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int k;
        cin >> k;
        vector<string> ps(k);
        for (auto& p : ps) cin >> p;
        string t;
        cin >> t;
        if (t == "-") t = "";
        vector<ll> c(k, 0);
        ll total = 0;
        for (int i = 0; i < k; i++) {
            for (int j = 0; j + (int)ps[i].size() <= (int)t.size(); j++) if (t.compare(j, ps[i].size(), ps[i]) == 0) c[i]++;
            total += c[i];
        }
        printf("%lld |", total);
        for (ll x : c) printf(" %lld", x);
        printf("\n");
    }
}
