#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/mod-kth-root.hpp"

// 解があれば 1 (返した x が x^k ≡ a を満たすか確かめる)、なければ -1
int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        ll a, k, p;
        scanf("%lld %lld %lld", &a, &k, &p);
        ll x = mod_kth_root(a, k, p);
        if (x == -1) {
            puts("-1");
            continue;
        }
        ll r = 1, b = x, e = k;
        for (; e; e >>= 1, b = b * b % p) if (e & 1) r = r * b % p;
        if (x < 0 || x >= p || r != ((a % p) + p) % p) printf("BAD %lld %lld %lld -> %lld\n", a, k, p, x);
        else puts("1");
    }
}
