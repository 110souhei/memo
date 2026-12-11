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
#include "../../Graph/general-matching.hpp"

// 出力: 最大マッチングの大きさ
// マッチングの正しさ (辺が実在する、mate が対称、頂点が重ならない) は中で確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        set<P> es;
        rep(i, m) {
            int u, v;
            cin >> u >> v;
            g.add_edge(u, v);
            es.insert({u, v});
            es.insert({v, u});
        }
        auto mate = general_matching(g);
        if ((int)mate.size() != n) {
            puts("BAD size");
            continue;
        }
        int c = 0;
        vector<int> cnt(n, 0);
        rep(v, n) {
            int u = mate[v];
            if (u < 0) {
                if (u != -1) puts("BAD value");
                continue;
            }
            if (u >= n || u == v) {
                puts("BAD value");
                continue;
            }
            if (mate[u] != v) puts("BAD mate");
            if (!es.count({v, u})) puts("BAD edge");
            cnt[v]++, cnt[u]++;
            c++;
        }
        rep(v, n) if (cnt[v] != 0 && cnt[v] != 2) puts("BAD overlap");
        printf("%d\n", c / 2);
    }
}
