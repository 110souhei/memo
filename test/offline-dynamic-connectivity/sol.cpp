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
#include "../../Graph/offline-dynamic-connectivity.hpp"

// 出力: 各ケースについて、答えを求めるクエリの答えを 1 行ずつ (連結かは 0 / 1)。ケースの終わりに "-"
// 値なしのコンストラクタ版の連結判定・成分の数・大きさも同じになるか確かめ、だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> a(n);
        rep(i, n) cin >> a[i];
        OfflineDynamicConnectivity dc(a), dc2(n);
        vector<int> id, id2;
        rep(i, q) {
            int t;
            cin >> t;
            if (t == 0 || t == 1 || t == 4) {
                int u, v;
                cin >> u >> v;
                if (t == 0) dc.add_edge(u, v), dc2.add_edge(u, v);
                if (t == 1) dc.erase_edge(u, v), dc2.erase_edge(u, v);
                if (t == 4) id.push_back(dc.query_same(u, v)), id2.push_back(dc2.query_same(u, v));
            } else if (t == 2) {
                int v;
                ll x;
                cin >> v >> x;
                dc.add_value(v, x);
            } else if (t == 3) {
                int v;
                cin >> v;
                id.push_back(dc.query_sum(v)), id2.push_back(-1);
            } else if (t == 5) {
                id.push_back(dc.query_count()), id2.push_back(dc2.query_count());
            } else {
                int v;
                cin >> v;
                id.push_back(dc.query_size(v)), id2.push_back(dc2.query_size(v));
            }
        }
        auto ans = dc.run(), ans2 = dc2.run();
        if (dc.run() != ans) puts("BAD rerun");
        rep(i, (int)id.size()) if (id[i] != i) puts("BAD id");
        int j = 0;
        rep(i, (int)id.size()) {
            if (id2[i] < 0) continue;
            if (id2[i] != j || ans2[j] != ans[i]) puts("BAD dc2");
            j++;
        }
        if (j != (int)ans2.size() || ans.size() != id.size()) puts("BAD size");
        for (ll x : ans) printf("%lld\n", x);
        puts("-");
    }
}
