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
#include "../../Graph/johnson.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    const ll INF_LIB = ::INF;
    const ll INF_OUT = 4000000000000000000LL;
    for (int tc = 0; tc < T; ++tc) {
        int n, m;
        cin >> n >> m;
        vector<tuple<int, int, long long>> edges;
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v;
            long long w;
            cin >> u >> v >> w;
            edges.emplace_back(u, v, w);
        }
        auto dist = johnson(n, edges);
        if (dist.empty()) {
            cout << "-1\n";
        } else {
            for (int i = 0; i < n; ++i) {
                for (int j = 0; j < n; ++j) {
                    ll d = dist[i][j];
                    if (d >= INF_LIB / 2) d = INF_OUT;
                    cout << d << (j + 1 == n ? '\n' : ' ');
                }
            }
        }
    }
    return 0;
}
