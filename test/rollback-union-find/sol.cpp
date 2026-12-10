#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/rollback-union-find.hpp"

// 出力: u は併合したか (0/1)、q は「same size(a) count」
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        RollbackUnionFind uf(n);
        vector<int> snaps;
        while (q--) {
            char c;
            cin >> c;
            if (c == 'u') {
                int a, b;
                cin >> a >> b;
                printf("%d\n", uf.unite(a, b) ? 1 : 0);
            } else if (c == 'z') {
                uf.undo();
            } else if (c == 's') {
                snaps.push_back(uf.snapshot());
            } else if (c == 'r') {
                uf.rollback(snaps.back());
                snaps.pop_back();
            } else {
                int a, b;
                cin >> a >> b;
                printf("%d %d %d\n", uf.same(a, b) ? 1 : 0, uf.size(a), uf.count());
            }
        }
    }
}
