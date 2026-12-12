#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/persistent-union-find.hpp"

// 出力: u は版 k で別の成分だったか (0/1)、s は 0/1、l は成分の最小の頂点、z はサイズ
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        PersistentUnionFind uf(n);
        int vers = 1;
        rep(i, q) {
            char c;
            cin >> c;
            if (c == 'u') {
                int k, a, b;
                cin >> k >> a >> b;
                bool m = !uf.same(k, a, b);
                int sa = uf.size(k, a), sb = uf.size(k, b);
                int v = uf.unite(k, a, b);
                if (v != vers) puts("BAD version");
                vers++;
                if (!uf.same(v, a, b) || uf.size(v, a) != (m ? sa + sb : sa)) puts("BAD unite");
                printf("%d\n", (int)m);
            } else if (c == 's') {
                int k, a, b;
                cin >> k >> a >> b;
                printf("%d\n", (int)uf.same(k, a, b));
            } else if (c == 'l') {
                int k, a;
                cin >> k >> a;
                int r = uf.leader(k, a);
                if (uf.leader(k, r) != r) puts("BAD leader");
                int mn = -1;
                rep(v, n) if (uf.leader(k, v) == r) {
                    mn = v;
                    break;
                }
                printf("%d\n", mn);
            } else {
                int k, a;
                cin >> k >> a;
                printf("%d\n", uf.size(k, a));
            }
        }
    }
}
