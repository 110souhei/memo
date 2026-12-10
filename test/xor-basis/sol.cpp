#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/xor-basis.hpp"

typedef unsigned long long ull;

// merge の確認用に、追加した値を半分ずつ別の基底にも入れてまとめたものと rank を比べる
int main() {
    int q;
    cin >> q;
    XorBasis<60> xb, h1, h2;
    int cnt = 0;
    while (q--) {
        int t;
        ull x;
        cin >> t >> x;
        if (t == 0) {
            printf("%d\n", (int)xb.insert(x));
            (cnt++ % 2 ? h1 : h2).insert(x);
            XorBasis<60> m = h1;
            m.merge(h2);
            if (m.rank != xb.rank) puts("BAD merge");
        } else if (t == 1) printf("%d\n", (int)xb.contains(x));
        else if (t == 2) printf("%llu\n", xb.max_xor(x));
        else if (t == 3) printf("%llu\n", xb.min_xor(x));
        else printf("%lld\n", x < (1ULL << xb.rank) ? (ll)xb.kth(x) : -1LL);
    }
}
