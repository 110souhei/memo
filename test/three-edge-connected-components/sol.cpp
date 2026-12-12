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
#include "../../Graph/three-edge-connected-components.hpp"

// 出力: 成分の個数 / 各成分の頂点の列 (昇順)。成分は最小の頂点の順
// comp と groups の食い違いは中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    ThreeEdgeConnectedComponents<int> reused;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        rep(i, m) {
            int u, v;
            cin >> u >> v;
            g.add_edge(u, v);
        }
        ThreeEdgeConnectedComponents<int> t(g);
        reused.build(g);
        if (reused.comp != t.comp || reused.groups != t.groups) puts("BAD build");
        if ((int)t.comp.size() != n || t.size() != (int)t.groups.size()) puts("BAD size");
        int total = 0;
        rep(i, t.size()) {
            if (t.groups[i].empty() || !is_sorted(t.groups[i].begin(), t.groups[i].end())) puts("BAD group");
            if (i > 0 && t.groups[i - 1][0] >= t.groups[i][0]) puts("BAD order");
            for (int v : t.groups[i]) if (t[v] != i || !t.same(v, t.groups[i][0])) puts("BAD comp");
            total += t.groups[i].size();
        }
        if (total != n) puts("BAD total");
        printf("%d\n", t.size());
        rep(i, t.size()) {
            for (int v : t.groups[i]) printf("%d ", v);
            puts("");
        }
    }
}
