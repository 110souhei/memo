// a → b が凸包の辺 ⇔ ほかの点がすべて a → b の真左か、線分 ab 上にある
// 辺を集めて、いちばん左下の点から反時計回りにたどる
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> Pt;

__int128 cr(Pt o, Pt a, Pt b) { return (__int128)(a.first - o.first) * (b.second - o.second) - (__int128)(a.second - o.second) * (b.first - o.first); }

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<Pt> ps(n);
        for (auto& [x, y] : ps) cin >> x >> y;
        sort(ps.begin(), ps.end());
        ps.erase(unique(ps.begin(), ps.end()), ps.end());
        n = ps.size();
        vector<Pt> h;
        if (n <= 2) h = ps;
        else {
            map<Pt, Pt> nxt;
            for (auto a : ps) for (auto b : ps) {
                if (a == b) continue;
                bool ok = true;
                for (auto c : ps) {
                    if (c == a || c == b) continue;
                    __int128 v = cr(a, b, c);
                    if (v > 0) continue;
                    if (v < 0) { ok = false; break; }
                    // 一直線上: 線分 ab の内側ならよい
                    if (min(a.first, b.first) <= c.first && c.first <= max(a.first, b.first) && min(a.second, b.second) <= c.second && c.second <= max(a.second, b.second)) continue;
                    ok = false;
                    break;
                }
                if (ok) nxt[a] = b;
            }
            Pt cur = ps[0];
            do {
                h.push_back(cur);
                cur = nxt[cur];
            } while (cur != ps[0] && (int)h.size() <= n);
        }
        __int128 s = 0;
        for (int i = 0; i < (int)h.size(); i++) {
            auto a = h[i], b = h[(i + 1) % h.size()];
            s += (__int128)a.first * b.second - (__int128)a.second * b.first;
        }
        printf("%d:", (int)h.size());
        for (auto [x, y] : h) printf(" (%lld,%lld)", x, y);
        printf(" %lld\n", (ll)s);
    }
}
