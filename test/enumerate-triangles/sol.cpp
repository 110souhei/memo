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
#include "../../Graph/enumerate-triangles.hpp"

// 出力: 三角形の個数と昇順の一覧 / 長さ 4 の閉路の個数 / 辺ごとの個数
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        Graph<int> g(n);
        rep(i, m) {
            int a, b;
            cin >> a >> b;
            g.add_edge(a, b);
        }
        // 重複して呼ばれたら個数が愚直解と合わなくなるので、set にせず vector のまま比べる
        vector<array<int, 3>> tri;
        enumerate_triangles(g, [&](int u, int v, int w) {
            array<int, 3> t = {u, v, w};
            sort(t.begin(), t.end());
            tri.push_back(t);
        });
        sort(tri.begin(), tri.end());
        if (adjacent_find(tri.begin(), tri.end()) != tri.end()) puts("BAD duplicate");
        printf("%d\n", (int)tri.size());
        for (auto& t : tri) printf("%d %d %d\n", t[0], t[1], t[2]);
        printf("%lld\n", count_c4(g));
        auto c = count_c4_edges(g);
        if ((int)c.size() != m) puts("BAD size");
        for (ll x : c) printf("%lld ", x);
        puts("");
    }
}
