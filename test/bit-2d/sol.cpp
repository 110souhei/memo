#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/bit-2d.hpp"

// クエリを先読みして加算する点を登録してから答える
int main() {
    int T;
    cin >> T;
    while (T--) {
        int q;
        cin >> q;
        vector<array<ll, 5>> qs(q);
        BIT2D<ll, ll> bit;
        for (auto& a : qs) {
            char c;
            cin >> c;
            if (c == 'a') {
                a[0] = 0;
                cin >> a[1] >> a[2] >> a[3];
                bit.add_point(a[1], a[2]);
            } else {
                a[0] = 1;
                cin >> a[1] >> a[2] >> a[3] >> a[4];
            }
        }
        bit.build();
        for (auto& a : qs) {
            if (a[0] == 0) bit.add(a[1], a[2], a[3]);
            else printf("%lld\n", bit.sum(a[1], a[2], a[3], a[4]));
        }
    }
}
