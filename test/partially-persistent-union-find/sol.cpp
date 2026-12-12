#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/partially-persistent-union-find.hpp"

// 出力: u は併合したか (0/1)、s は 0/1、l は成分の最小の頂点、z はサイズ、c は時刻 (-1 あり)
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        PartiallyPersistentUnionFind uf(n);
        rep(i, q) {
            char c;
            cin >> c;
            if (c == 'u') {
                int a, b;
                cin >> a >> b;
                int before = uf.now;
                bool m = uf.unite(a, b);
                if (uf.now != before + 1) puts("BAD now");
                printf("%d\n", (int)m);
            } else if (c == 's') {
                int t, a, b;
                cin >> t >> a >> b;
                printf("%d\n", (int)uf.same(t, a, b));
            } else if (c == 'l') {
                int t, a;
                cin >> t >> a;
                int r = uf.leader(t, a);
                if (uf.leader(t, r) != r) puts("BAD leader");
                int mn = -1;
                rep(v, n) if (uf.leader(t, v) == r) {
                    mn = v;
                    break;
                }
                printf("%d\n", mn);
            } else if (c == 'z') {
                int t, a;
                cin >> t >> a;
                printf("%d\n", uf.size(t, a));
            } else {
                int a, b;
                cin >> a >> b;
                printf("%d\n", uf.connected_time(a, b));
            }
        }
    }
}
