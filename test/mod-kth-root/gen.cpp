// 使い方: gen <seed>
// 出力: T / 各行「a k p」(p は素数)。
// 前半: 100 未満の素数 2 つ (p = 2 を多めに) について、全ての a (0 <= a < p) と k (0 <= k <= 2p) の組。
// 後半: 20000 未満の素数で、p - 1 が q^2 (q >= 3) や 2 の高い冪で割れるものを多めに。k は p - 1 の約数の倍数や 10^9 程度の値、
// a は y^k (解があるもの) を多めにし、負や p 以上の a も少し混ぜる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

ll pw(ll x, ll e, ll p) {
    ll r = 1 % p;
    for (x %= p; e; e >>= 1, x = x * x % p) if (e & 1) r = r * x % p;
    return r;
}

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const int N = 20000;
    vector<bool> comp(N);
    vector<int> small, ps, deep;
    for (int i = 2; i < N; i++) {
        if (comp[i]) continue;
        for (int j = 2 * i; j < N; j += i) comp[j] = true;
        ps.push_back(i);
        if (i < 100) small.push_back(i);
    }
    for (int p : ps) {
        int m = p - 1, best = 1;
        for (int q = 2; q * q <= m; q++) {
            int e = 0;
            while (m % q == 0) m /= q, e++;
            if (e >= 2 && q >= 3) best = max(best, q);
            if (q == 2 && e >= 6) best = max(best, 2);
        }
        if (best > 1) deep.push_back(p);
    }
    vector<array<ll, 3>> out;
    for (int t = 0; t < 2; t++) {
        int p = rng() % 4 == 0 ? 2 : small[rng() % small.size()];
        for (int a = 0; a < p; a++)
            for (int k = 0; k <= 2 * p; k++) out.push_back({a, k, p});
    }
    for (int t = 0; t < 100; t++) {
        ll p = rng() % 3 ? deep[rng() % deep.size()] : ps[rng() % ps.size()];
        vector<ll> divs;
        for (ll d = 1; d < p; d++) if ((p - 1) % d == 0) divs.push_back(d);
        ll k;
        int r = rng() % 6;
        if (r == 0) k = rng() % 1000000001;
        else if (r == 1) k = rng() % (3 * p);
        else k = divs[rng() % divs.size()] * (1 + rng() % 3);
        if (rng() % 20 == 0) k = rng() % 2;
        ll a = rng() % p;
        if (rng() % 2) a = pw(rng() % p, k, p);
        if (rng() % 20 == 0) a += (ll)(rng() % 3 - 1) * p;
        out.push_back({a, k, p});
    }
    shuffle(out.begin(), out.end(), rng);
    printf("%d\n", (int)out.size());
    for (auto [a, k, p] : out) printf("%lld %lld %lld\n", a, k, p);
}
