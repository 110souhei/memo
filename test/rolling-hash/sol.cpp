#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/rolling-hash.hpp"

// 各クエリで「2 つの区間が等しいか」と lcp を出す
// concat は s[l1, r1) + t[l2, r2) を直接ハッシュしたものと比べ、違えば BAD
int main() {
    string s, t;
    int q;
    cin >> s >> t >> q;
    RollingHash hs(s), ht(t);
    while (q--) {
        int l1, r1, l2, r2;
        cin >> l1 >> r1 >> l2 >> r2;
        bool eq = r1 - l1 == r2 - l2 && hs.get(l1, r1) == ht.get(l2, r2);
        printf("%d %d\n", (int)eq, hs.lcp(ht, l1, r1, l2, r2));
        string u = s.substr(l1, r1 - l1) + t.substr(l2, r2 - l2);
        RollingHash hu(u);
        if (RollingHash::concat(hs.get(l1, r1), ht.get(l2, r2), r2 - l2) != hu.get(0, u.size())) puts("BAD concat");
    }
}
