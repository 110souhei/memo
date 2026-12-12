#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/range-mode.hpp"

// 出力: クエリごとに「最頻値 (同数なら最小) 個数」。空の区間は「0 0」
// 返した値が区間にちょうどその個数あるかを中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        rep(i, n) cin >> a[i];
        const RangeMode<ll> rm(a);
        while (q--) {
            int l, r;
            cin >> l >> r;
            auto [v, c] = rm.query(l, r);
            if (count(a.begin() + l, a.begin() + r, v) != c) puts("BAD count");
            printf("%lld %d\n", v, c);
        }
    }
}
