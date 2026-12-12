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
#include "../../Graph/maximum-independent-set.hpp"

// 出力: 最大独立集合の大きさ
// 返した列が昇順で、独立集合 (自己ループのある頂点を含まない) であることを中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        vector<P> es(m);
        rep(i, m) {
            cin >> es[i].first >> es[i].second;
            g.add_edge(es[i].first, es[i].second);
        }
        auto res = maximum_independent_set(g);
        vector<int> in(n, 0);
        rep(i, (int)res.size()) {
            int v = res[i];
            if (v < 0 || v >= n || (i > 0 && res[i - 1] >= v)) {
                puts("BAD order");
                break;
            }
            in[v] = 1;
        }
        for (auto [u, v] : es) if (in[u] && in[v]) puts("BAD edge");
        printf("%d\n", (int)res.size());
    }
}
