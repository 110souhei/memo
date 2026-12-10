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
#include "../../Graph/lowlink.hpp"

// 橋の辺番号 (昇順)、関節点、二重辺連結成分 (出てきた順に番号を振り直す)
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
            g.add_edge(u, v);
        }
        LowLink<int> ll_(g);
        vector<int> br;
        for (auto& e : ll_.bridges) br.push_back(e.idx);
        sort(br.begin(), br.end());
        for (int i = 0; i < m; i++) if (ll_.is_bridge[i] != binary_search(br.begin(), br.end(), i)) puts("BAD is_bridge");
        printf("B:");
        for (int x : br) printf(" %d", x);
        printf(" A:");
        for (int x : ll_.articulation) printf(" %d", x);
        auto c = ll_.two_edge_components(g);
        map<int, int> re;
        printf(" C:");
        for (int v = 0; v < n; v++) {
            if (!re.count(c[v])) re[c[v]] = re.size();
            printf(" %d", re[c[v]]);
        }
        printf("\n");
    }
}
