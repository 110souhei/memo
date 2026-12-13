// 全点を列挙してすべてのクエリの答えを直接計算する
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N, Q;
        cin >> N >> Q;
        vector<pair<ll,ll>> pts(N);
        for (int i = 0; i < N; ++i) {
            cin >> pts[i].first >> pts[i].second;
        }
        for (int qi = 0; qi < Q; ++qi) {
            int type;
            cin >> type;
            if (type == 0) { // nearest distance query
                ll x, y;
                cin >> x >> y;
                ll best = LLONG_MAX;
                for (auto [px, py] : pts) {
                    ll dx = px - x;
                    ll dy = py - y;
                    ll d = dx*dx + dy*dy;
                    if (d < best) best = d;
                }
                cout << best << '\n';
            } else {          // rectangle count query
                ll x1, x2, y1, y2;
                cin >> x1 >> x2 >> y1 >> y2;
                if (x1 > x2) swap(x1, x2);
                if (y1 > y2) swap(y1, y2);
                ll cnt = 0;
                for (auto [px, py] : pts) {
                    if (x1 <= px && px <= x2 && y1 <= py && py <= y2) ++cnt;
                }
                cout << cnt << '\n';
            }
        }
    }
    return 0;
}
