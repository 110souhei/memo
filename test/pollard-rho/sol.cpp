#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/pollard-rho.hpp"

// n が素数か、と素因数分解
int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n;
        int k;
        cin >> n >> k;
        for (int i = 0; i < 2 * k; i++) {
            ll dummy;
            cin >> dummy;
        }
        auto f = pollard_factorize(n);
        printf("%d", (int)miller_rabin(n));
        for (auto [p, e] : f) printf(" %lld^%d", p, e);
        printf("\n");
    }
}
