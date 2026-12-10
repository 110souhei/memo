// 約数を 1 から x まで全部試す。φ は gcd を全部数える (x が大きいときは約数から計算)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int N, q;
    cin >> N >> q;
    while (q--) {
        int x;
        cin >> x;
        vector<ll> d;
        for (int i = 1; i <= x; i++) if (x % i == 0) d.push_back(i);
        bool pr = d.size() == 2;
        // 素因数: 約数のうち素数のもの
        vector<pair<ll, int>> f;
        for (ll p : d) {
            if (p < 2) continue;
            bool ok = true;
            for (ll v : d) if (v > 1 && v < p && p % v == 0) ok = false;
            if (!ok) continue;
            int e = 0;
            for (ll y = x; y % p == 0; y /= p) e++;
            f.push_back({p, e});
        }
        ll phi = 0;
        if (x <= 20000) {
            for (int i = 1; i <= x; i++) if (gcd(i, x) == 1) phi++;
        } else {
            phi = x;
            for (auto [p, e] : f) phi = phi / p * (p - 1);
        }
        printf("%d %lld |", (int)pr, phi);
        for (auto [p, k] : f) printf(" %lld^%d", p, k);
        printf(" | %d:", (int)d.size());
        for (ll v : d) printf(" %lld", v);
        printf("\n");
    }
    // 素数の個数: 素朴な篩
    vector<bool> comp(N + 1, false);
    int cnt = 0;
    for (int i = 2; i <= N; i++) {
        if (comp[i]) continue;
        cnt++;
        for (ll j = (ll)i * i; j <= N; j += i) comp[j] = true;
    }
    printf("%d\n", cnt);
}
