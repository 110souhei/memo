// 使い方: gen <seed>
// 出力: T / 各ケース
//   多角形: 「0 n conv / x y (n 行) / q / x y (q 行)」 conv = 1 なら反時計回りの凸多角形 (n = 1, 2 もある)
//   線分:   「1 q / ax ay bx by cx cy dx dy (q 行)」
// 小さい座標で作り、一部は 10^9 規模まで軸ごとに拡大する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> Pt;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (unsigned long long)(r - l + 1)); }
ll cr(Pt o, Pt a, Pt b) { return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first); }
ll dt(Pt o, Pt a, Pt b) { return (a.first - o.first) * (b.first - o.first) + (a.second - o.second) * (b.second - o.second); }
bool on(Pt a, Pt b, Pt p) { return cr(a, b, p) == 0 && dt(p, a, b) <= 0; }
bool touch(Pt a, Pt b, Pt c, Pt d) {
    if (on(a, b, c) || on(a, b, d) || on(c, d, a) || on(c, d, b)) return true;
    return (cr(a, b, c) > 0) != (cr(a, b, d) > 0) && (cr(c, d, a) > 0) != (cr(c, d, b) > 0);
}

bool simple(const vector<Pt>& p) {
    int n = p.size();
    if (n < 3) return false;
    for (int i = 0; i < n; i++) {
        Pt a = p[i], b = p[(i + 1) % n], c = p[(i + 2) % n];
        if (a == b) return false;
        if (cr(b, a, c) == 0 && dt(b, a, c) >= 0) return false;  // 折り返し
        for (int j = i + 2; j < n; j++) {
            if (i == 0 && j == n - 1) continue;
            if (touch(a, b, p[j], p[(j + 1) % n])) return false;
        }
    }
    return true;
}

vector<Pt> points(int n, ll W) {
    set<Pt> s;
    n = min<ll>(n, (W + 1) * (W + 1));
    while ((int)s.size() < n) s.insert({rnd(0, W), rnd(0, W)});
    vector<Pt> p(s.begin(), s.end());
    shuffle(p.begin(), p.end(), rng);
    return p;
}

vector<Pt> hull(vector<Pt> p) {
    sort(p.begin(), p.end());
    p.erase(unique(p.begin(), p.end()), p.end());
    if (p.size() <= 2) return p;
    vector<Pt> h;
    for (int t = 0; t < 2; t++) {
        size_t base = h.size();
        for (Pt q : p) {
            while (h.size() >= base + 2 && cr(h[h.size() - 2], h.back(), q) <= 0) h.pop_back();
            h.push_back(q);
        }
        h.pop_back();
        reverse(p.begin(), p.end());
    }
    return h;
}

// 星形: 重心のまわりの偏角の順につなぐ
vector<Pt> star(int n, ll W) {
    auto p = points(n, W);
    double cx = 0.013, cy = 0.007;
    for (auto [x, y] : p) cx += (double)x / p.size(), cy += (double)y / p.size();
    sort(p.begin(), p.end(), [&](Pt a, Pt b) { return atan2(a.second - cy, a.first - cx) < atan2(b.second - cy, b.first - cx); });
    return p;
}

// ランダムな順につないで、交わる辺を 2-opt でほどく
vector<Pt> untangle(int n, ll W) {
    auto p = points(n, W);
    n = p.size();
    for (int it = 0; it < 300; it++) {
        vector<pair<int, int>> bad;
        for (int i = 0; i < n; i++) for (int j = i + 2; j < n; j++) {
            if (i == 0 && j == n - 1) continue;
            if (touch(p[i], p[i + 1], p[j], p[(j + 1) % n])) bad.push_back({i, j});
        }
        if (bad.empty()) break;
        auto [i, j] = bad[rng() % bad.size()];
        reverse(p.begin() + i + 1, p.begin() + j + 1);
    }
    return p;
}

// 階段状 (水平・垂直の辺だけ。一直線上に続く頂点もある)
vector<Pt> comb(ll W) {
    vector<Pt> p = {{0, 0}, {W, 0}};
    for (ll x = W - 1; x >= 0; x--) {
        ll h = rnd(1, W);
        p.push_back({x + 1, h}), p.push_back({x, h});
    }
    p.erase(unique(p.begin(), p.end()), p.end());
    return p;
}

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 24;
    printf("%d\n", T);
    while (T--) {
        bool big = rng() % 3 == 0;
        ll sx = 1, sy = 1, ox = 0, oy = 0;
        auto scale = [&](ll W) {
            if (big) {
                sx = 2000000000 / W, sy = 2000000000 / W;
                ox = oy = -1000000000;
                if (rng() % 3 == 0) sx = rnd(1, sx), sy = rnd(1, sy);
            } else {
                ox = -rnd(0, W), oy = -rnd(0, W);
            }
        };
        auto out = [&](Pt p, char e) { printf("%lld %lld%c", p.first * sx + ox, p.second * sy + oy, e); };
        if (rng() % 4 == 0) {
            int q = 60;
            ll W = rnd(1, 5);
            scale(W);
            printf("1 %d\n", q);
            while (q--) {
                Pt s[4];
                for (auto& [x, y] : s) x = rnd(0, W), y = rnd(0, W);
                int k = rng() % 8;
                if (k == 0) s[1] = s[0];
                if (k == 1) s[3] = s[2];
                if (k == 2) s[1] = s[0], s[3] = s[2];
                if (k == 3) s[2] = s[rng() % 2];
                if (k == 4) {  // 全部一直線上
                    int d = rng() % 4;
                    for (auto& [x, y] : s) y = d == 0 ? 0 : d == 1 ? x : d == 2 ? W - x : y, x = d == 3 ? 0 : x;
                }
                for (int i = 0; i < 4; i++) out(s[i], i == 3 ? '\n' : ' ');
            }
            continue;
        }
        int kind = rng() % 4;
        ll W = rnd(kind == 0 ? 1 : 2, 9);
        vector<Pt> p;
        if (kind == 0) {
            p = hull(points(rnd(1, 20), W));
            rotate(p.begin(), p.begin() + rng() % p.size(), p.end());
        } else {
            do {
                int n = rnd(3, 16);
                p = kind == 1 ? star(n, W) : kind == 2 ? untangle(n, W) : comb(W);
            } while (!simple(p));
            if (rng() % 2) for (auto& [x, y] : p) swap(x, y);
            if (rng() % 2) for (auto& [x, y] : p) x = W - x;
            if (rng() % 2) for (auto& [x, y] : p) y = W - y;
            if (rng() % 2) reverse(p.begin(), p.end());
            rotate(p.begin(), p.begin() + rng() % p.size(), p.end());
        }
        scale(W);
        printf("0 %d %d\n", (int)p.size(), kind == 0);
        for (Pt v : p) out(v, '\n');
        // 小さい座標では 1 つ外側まで、範囲内の格子点を全部聞く
        ll m = big ? 0 : 1;
        printf("%lld\n", (W + 1 + 2 * m) * (W + 1 + 2 * m));
        for (ll x = -m; x <= W + m; x++) for (ll y = -m; y <= W + m; y++) out({x, y}, '\n');
    }
}
