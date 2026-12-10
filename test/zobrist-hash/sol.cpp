#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/zobrist-hash.hpp"

int main() {
    int n, m;
    cin >> n >> m;
    vector<ll> a(n), b(m);
    for (auto& x : a) cin >> x;
    for (auto& x : b) cin >> x;
    ZobristHash zh;  // A と B で同じ割り当てを使う
    auto sa = zh.prefix_set(a), sb = zh.prefix_set(b);
    auto ma = zh.prefix_multiset(a), mb = zh.prefix_multiset(b);
    int q;
    cin >> q;
    while (q--) {
        int t;
        cin >> t;
        bool ok;
        if (t == 1) {
            int i, j;
            cin >> i >> j;
            ok = sa[i] == sb[j];
        } else {
            int l1, r1, l2, r2;
            cin >> l1 >> r1 >> l2 >> r2;
            ok = ma[r1] - ma[l1] == mb[r2] - mb[l2];
        }
        puts(ok ? "Yes" : "No");
    }
}
