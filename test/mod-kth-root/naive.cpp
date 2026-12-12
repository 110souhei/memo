// x = 0, 1, ..., p - 1 を全て試し (0^0 = 1)、x^k ≡ a となるものがあれば 1、なければ -1
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        ll a, k, p;
        scanf("%lld %lld %lld", &a, &k, &p);
        a = (a % p + p) % p;
        int ans = -1;
        for (ll x = 0; x < p && ans == -1; x++) {
            ll r = 1, b = x, e = k;
            for (; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p;
            if (r == a) ans = 1;
        }
        printf("%d\n", ans);
    }
}
