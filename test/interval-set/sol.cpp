#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/interval-set.hpp"

// 各操作の結果と、そのあとの total と区間の個数
int main() {
    int q;
    cin >> q;
    IntervalSet s;
    while (q--) {
        int t;
        ll a, b;
        cin >> t >> a >> b;
        if (t == 0) printf("%lld", s.insert(a, b));
        else if (t == 1) printf("%lld", s.erase(a, b));
        else if (t == 2) {
            auto r = s.get(a);
            if (r) printf("%lld %lld", r->first, r->second);
            else printf("N %d", (int)s.contains(a));
        } else printf("%lld", s.mex(a));
        printf(" | %lld %d\n", s.total, (int)s.mp.size());
    }
}
