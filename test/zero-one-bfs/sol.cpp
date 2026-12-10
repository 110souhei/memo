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
#include "../../Graph/zero-one-bfs.hpp"

// 複数始点からの距離と、最初の始点 1 つからの距離 (行けなければ -1)
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<int> src(k);
        for (auto& s : src) cin >> s;
        Graph<int> g(n);
        for (int i = 0; i < m; i++) {
            int u, v, w;
            cin >> u >> v >> w;
            g.add_d_edge(u, v, w);
        }
        for (auto d : {zero_one_bfs(g, src), zero_one_bfs(g, src[0])}) {
            for (int x : d) printf("%d ", x == numeric_limits<int>::max() ? -1 : x);
            printf("\n");
        }
    }
}
