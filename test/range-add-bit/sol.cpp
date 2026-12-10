#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/range-add-bit.hpp"

// 初期値つきで作ったものと、空から作って 1 つずつ足したものの 2 つで答えを比べる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        for (auto& x : a) cin >> x;
        RangeAddBIT<ll> bit(a), bit2(n);
        rep(i, n) bit2.add(i, a[i]);
        while (q--) {
            char c;
            cin >> c;
            if (c == 'a') {
                int l, r;
                ll x;
                cin >> l >> r >> x;
                bit.add(l, r, x), bit2.add(l, r, x);
            } else if (c == 'p') {
                int i;
                ll x;
                cin >> i >> x;
                bit.add(i, x), bit2.add(i, x);
            } else if (c == 's') {
                int l, r;
                cin >> l >> r;
                if (bit.sum(l, r) != bit2.sum(l, r)) puts("BAD build");
                printf("%lld\n", bit.sum(l, r));
            } else {
                int i;
                cin >> i;
                printf("%lld\n", bit.get(i));
            }
        }
    }
}
