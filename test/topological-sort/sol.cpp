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
#include "../../Graph/topological-sort.hpp"

// 辞書順最小のトポロジカル順序 (閉路があれば -1)
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        for (int i = 0; i < m; i++) {
            int u, v;
            cin >> u >> v;
            g.add_d_edge(u, v);
        }
        auto ord = topological_sort(g);
        if (ord.empty()) puts("-1");
        else {
            for (int v : ord) printf("%d ", v);
            printf("\n");
        }
    }
}
