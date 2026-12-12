// 平行移動と軸ごとの拡大で内外・交差は変わらないので、座標を小さく直してから全探索する
// 面積: 頂点の x 座標で縦の帯に分け、帯の中央での断面の長さ × 幅を足す。符号は左端の頂点の曲がる向き
// 内外: 境界は辺の上の格子点を全部並べて調べ、それ以外は辺を見込む角の和 (回転数) で決める
// 格子点: 範囲の格子点を全部、上の方法で分類して数える
// 線分: ab 上の有理点 a + (k / q)(b - a) を全部調べ、cd 上にあるものを探す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef pair<ll, ll> Pt;

ll cr(Pt o, Pt a, Pt b) { return (a.first - o.first) * (b.second - o.second) - (a.second - o.second) * (b.first - o.first); }

// 座標を 0 以上の小さい整数に直す。{x の倍率, y の倍率} を返す
pair<ll, ll> shrink(vector<Pt*> v) {
    ll mx = LLONG_MAX, my = LLONG_MAX, gx = 0, gy = 0;
    for (auto p : v) mx = min(mx, p->first), my = min(my, p->second);
    for (auto p : v) gx = gcd(gx, p->first - mx), gy = gcd(gy, p->second - my);
    if (!gx) gx = 1;
    if (!gy) gy = 1;
    for (auto p : v) p->first = (p->first - mx) / gx, p->second = (p->second - my) / gy;
    return {gx, gy};
}

ll area2(const vector<Pt>& p) {
    int n = p.size();
    if (n < 3) return 0;
    set<ll> xs;
    for (auto [x, y] : p) xs.insert(x);
    long double s = 0;
    for (auto it = xs.begin(); next(it) != xs.end(); ++it) {
        long double l = *it, r = *next(it), m = (l + r) / 2;
        vector<long double> ys;
        for (int i = 0; i < n; i++) {
            Pt a = p[i], b = p[(i + 1) % n];
            if (min(a.first, b.first) < m && m < max(a.first, b.first))
                ys.push_back(a.second + (long double)(b.second - a.second) * (m - a.first) / (b.first - a.first));
        }
        sort(ys.begin(), ys.end());
        for (size_t i = 0; i + 1 < ys.size(); i += 2) s += (ys[i + 1] - ys[i]) * (r - l);
    }
    int i = min_element(p.begin(), p.end()) - p.begin();
    return llroundl(2 * s) * (cr(p[(i + n - 1) % n], p[i], p[(i + 1) % n]) > 0 ? 1 : -1);
}

int classify(const vector<Pt>& ps, Pt p) {
    int n = ps.size();
    double w = 0;
    for (int i = 0; i < n; i++) {
        Pt a = ps[i], b = ps[(i + 1) % n];
        ll dx = b.first - a.first, dy = b.second - a.second, g = max(1LL, gcd(dx, dy));
        for (ll k = 0; k <= g; k++) if (Pt(a.first + dx / g * k, a.second + dy / g * k) == p) return 1;
        double dot = (a.first - p.first) * (b.first - p.first) + (a.second - p.second) * (b.second - p.second);
        w += atan2((double)cr(p, a, b), dot);
    }
    return llround(w / (2 * acos(-1.0))) != 0 ? 2 : 0;
}

bool intersect(Pt a, Pt b, Pt c, Pt d) {
    ll W = 1;
    for (Pt p : {a, b, c, d}) W = max({W, p.first, p.second});
    // 交点の分母は |(b - a) x (d - c)| <= 2W^2 か、ab 上の格子点の分母 (W 以下)
    for (ll q = 1; q <= 2 * W * W; q++) for (ll k = 0; k <= q; k++) {
        Pt p(a.first * q + (b.first - a.first) * k, a.second * q + (b.second - a.second) * k);
        Pt u(c.first * q, c.second * q), v(d.first * q, d.second * q);
        ll dot = (u.first - p.first) * (v.first - p.first) + (u.second - p.second) * (v.second - p.second);
        if (cr(p, u, v) == 0 && dot <= 0) return true;
    }
    return false;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, n;
        cin >> type >> n;
        if (type == 1) {
            while (n--) {
                Pt s[4];
                for (auto& [x, y] : s) cin >> x >> y;
                shrink({&s[0], &s[1], &s[2], &s[3]});
                putchar('0' + intersect(s[0], s[1], s[2], s[3]));
            }
            puts("");
            continue;
        }
        int conv, q;
        cin >> conv;
        vector<Pt> ps(n);
        for (auto& [x, y] : ps) cin >> x >> y;
        cin >> q;
        vector<Pt> qs(q);
        for (auto& [x, y] : qs) cin >> x >> y;
        ll mx = 0;
        for (auto [x, y] : ps) mx = max({mx, abs(x), abs(y)});
        ll in = 0, on = 0;
        bool small = n >= 3 && mx <= 100;
        if (small) {
            for (ll x = -mx; x <= mx; x++) for (ll y = -mx; y <= mx; y++) {
                int c = classify(ps, {x, y});
                in += c == 2, on += c == 1;
            }
        }
        vector<Pt*> all;
        for (auto& p : ps) all.push_back(&p);
        for (auto& p : qs) all.push_back(&p);
        auto [gx, gy] = shrink(all);
        printf("%lld", area2(ps) * gx * gy);
        if (small) printf(" %lld %lld", in, on);
        puts("");
        string a;
        for (Pt p : qs) a += '0' + classify(ps, p);
        puts(a.c_str());
        if (conv) puts(a.c_str());
    }
}
