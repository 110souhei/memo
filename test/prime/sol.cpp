#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/prime.hpp"

// 各 x の 素数判定 / 素因数分解 / 約数 / φ を篩の版と O(√n) の版で求め、違えば BAD
// 最後に篩の素数の個数を出す
int main() {
    int N, q;
    cin >> N >> q;
    Sieve sv(N);
    while (q--) {
        int x;
        cin >> x;
        auto f = sv.factorize(x);
        auto g = factorize(x);
        auto d = sv.divisors(x);
        auto e = divisors(x);
        if (sv.is_prime(x) != is_prime(x)) puts("BAD is_prime");
        if (f.size() != g.size()) puts("BAD factorize");
        else for (int i = 0; i < (int)f.size(); i++) if (f[i].first != g[i].first || f[i].second != g[i].second) puts("BAD factorize");
        if (vector<ll>(d.begin(), d.end()) != e) puts("BAD divisors");
        printf("%d %lld |", (int)is_prime(x), euler_phi(x));
        for (auto [p, k] : g) printf(" %lld^%d", p, k);
        printf(" | %d:", (int)e.size());
        for (ll v : e) printf(" %lld", v);
        printf("\n");
    }
    printf("%d\n", (int)sv.primes.size());
}
