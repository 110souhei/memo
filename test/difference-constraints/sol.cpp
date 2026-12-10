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
#include "../../Graph/difference-constraints.hpp"

// x_s = 0 のときの x_t の最大値 (矛盾なら NO、上限なしなら INF)。solution() が制約を満たすかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t;
        cin >> n >> m >> s >> t;
        DifferenceConstraints<ll> dc(n);
        vector<array<ll, 3>> cs(m);
        for (auto& c : cs) {
            cin >> c[0] >> c[1] >> c[2];
            dc.add(c[0], c[1], c[2]);
        }
        auto x = dc.solution();
        if (!x.empty()) {
            for (auto& c : cs) if (x[c[1]] - x[c[0]] > c[2]) puts("BAD solution");
        }
        auto d = dc.max_from(s);
        if (d.empty() != x.empty()) puts("BAD feasible");
        if (d.empty()) puts("NO");
        else if (d[t] == numeric_limits<ll>::max()) puts("INF");
        else printf("%lld\n", d[t]);
    }
}
