#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/enumerate-quotients.hpp"

// 出力: isqrt(n) / (n が小さければ) 区間の列「値 l r」
int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n;
        cin >> n;
        printf("%lld\n", isqrt(n));
        if (n > 100000) continue;
        auto v = enumerate_quotients(n);
        printf("%d:", (int)v.size());
        for (auto [q, l, r] : v) printf(" %lld,%lld,%lld", q, l, r);
        printf("\n");
    }
}
