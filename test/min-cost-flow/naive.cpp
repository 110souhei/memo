// 各辺の流量を全部試す (容量 <= 3、辺 <= 6 本)。流量 f ごとの最小コストを求め、傾きが変わる点を出す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t, L;
        cin >> n >> m >> s >> t >> L;
        vector<array<int, 4>> es(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2] >> e[3];
        map<int, ll> best;
        vector<int> x(m, 0);
        function<void(int)> rec = [&](int i) {
            if (i == m) {
                vector<int> net(n, 0);
                ll c = 0;
                for (int k = 0; k < m; k++) net[es[k][0]] -= x[k], net[es[k][1]] += x[k], c += (ll)x[k] * es[k][3];
                for (int v = 0; v < n; v++) if (v != s && v != t && net[v] != 0) return;
                int f = net[t];
                if (f < 0 || net[s] != -f) return;
                if (!best.count(f) || c < best[f]) best[f] = c;
                return;
            }
            for (int v = 0; v <= es[i][2]; v++) x[i] = v, rec(i + 1);
        };
        rec(0);
        int F = best.rbegin()->first;
        // 0..F の全部の流量が実現できる (最小費用は凸)
        vector<pair<int, ll>> pts = {{0, best[0]}};
        for (int f = 1; f <= F; f++) {
            ll sl = best[f] - best[f - 1];
            if (pts.size() >= 2) {
                auto [f0, c0] = pts[pts.size() - 2];
                auto [f1, c1] = pts.back();
                if ((c1 - c0) == sl * (f1 - f0)) pts.pop_back();
            }
            pts.push_back({f, best[f]});
        }
        for (auto [f, c] : pts) printf("%d:%lld ", f, c);
        int g = min(L, F);
        printf("| %d %lld\n", g, best[g]);
    }
}
