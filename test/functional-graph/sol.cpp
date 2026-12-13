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
#include "../../Graph/functional-graph.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<int> f(n);
        for (int i = 0; i < n; ++i) cin >> f[i];
        FunctionalGraph fg(f);
        while (q--) {
            int type;
            cin >> type;
            if (type == 0) {
                int v; cin >> v;
                cout << fg.dist(v) << "\n";
            } else if (type == 1) {
                int v; cin >> v;
                cout << fg.cycle_len(v) << "\n";
            } else if (type == 2) {
                int u, v; cin >> u >> v;
                cout << (fg.same_cycle(u, v) ? 1 : 0) << "\n";
            } else { // type == 3
                int v; long long k; cin >> v >> k;
                cout << fg.jump(v, k) << "\n";
            }
        }
    }
    return 0;
}
