// 頂点の組を 1 つずつ併合する (成分番号 = 成分の最小の頂点、の配列を毎回塗り替える)。答えは定義どおり全部の組を見る
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll mod = 998244353;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, q;
        scanf("%d %d", &n, &q);
        vector<ll> x(n);
        for (ll& v : x) scanf("%lld", &v);
        vector<int> id(n);
        iota(id.begin(), id.end(), 0);
        while (q--) {
            int k, a, b;
            scanf("%d %d %d", &k, &a, &b);
            int merged = 0;
            for (int i = 0; i < k; i++) {
                int s = id[a + i], t = id[b + i];
                if (s == t) continue;
                merged++;
                for (int& c : id) if (c == s || c == t) c = min(s, t);
            }
            ll ans = 0;
            for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) {
                if (id[i] == id[j]) ans = (ans + x[i] * x[j]) % mod;
            }
            printf("%lld %d %d\n", ans, merged, (int)set<int>(id.begin(), id.end()).size());
        }
        for (int i = 0; i < n; i++) {
            int size = 0;
            ll sum = 0;
            for (int j = 0; j < n; j++) if (id[i] == id[j]) size++, sum += x[j];
            printf("%d %d %lld\n", id[i], size, sum % mod);
        }
    }
}
