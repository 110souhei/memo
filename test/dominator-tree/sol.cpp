#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/graph-template.hpp"
#include "../../Graph/dominator-tree.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, root;
        cin >> n >> m >> root;
        Graph<int> g(n);
        rep(i, m) {
            int u, v;
            cin >> u >> v;
            g.add_d_edge(u, v);
        }
        for (int x : dominator_tree(g, root)) printf("%d ", x);
        printf("\n");
    }
}
