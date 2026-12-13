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
#include "../../Graph/minimum-mean-cycle.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<tuple<int, int, ll>> edges;
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v; ll w;
            cin >> u >> v >> w;
            edges.emplace_back(u, v, w);
        }
        auto res = minimum_mean_cycle(n, edges);
        cout << res.first << ' ' << res.second << '\n';
    }
    return 0;
}
