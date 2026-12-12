// 各ケースの余りを出力する
#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);
#include "../../Math/tetration.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int type;
        scanf("%d", &type);
        if (type == 0) {
            ll a, b, m;
            scanf("%lld %lld %lld", &a, &b, &m);
            printf("%lld\n", PowerTower(m).tetration(a, b));
        } else {
            int n;
            ll m;
            scanf("%d %lld", &n, &m);
            vector<ll> a(n);
            for (auto& x : a) scanf("%lld", &x);
            printf("%lld\n", PowerTower(m).tower(a));
        }
    }
}
