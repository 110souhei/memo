// 使い方: gen <seed> [big]
// 出力: T  (20 <= T <= 50, or T = 1 in big mode)
// それぞれのテストケースは空行で区切られ、以下の形式に従う:
//   nP nQ                       (P と Q の頂点数, 3 <= nP,nQ <= 8 で small, 200000 で big)
//   nP 行:  "x y" (P の頂点 CCW で整数座標)
//   nQ 行:  "x y" (Q の頂点 CCW で整数座標)
// なお、big モードでは nP = nQ = 200000, 座標は 0..1e9 の範囲。
// 空行以外は存在しない。
// 
// 答え: 各テストケースごとに 1 行だけを出力する。
// その 1 行は P と Q の最小距離を 10^-6 まで正確に丸めた浮動小数点数である
// （距離が 0 円なら 0.000000 と出力）
// 例えば:
//
// 0.000000
// 2.236068
// ...

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Point{ ll x, y; };

ll cross(const Point& a,const Point& b){ return a.x*b.y-a.y*b.x; }
Point sub(const Point& a,const Point& b){ return {a.x-b.x,a.y-b.y}; }

bool is_clockwise(const vector<Point>& poly) {
    ll sum = 0;
    for (size_t i = 0; i < poly.size(); ++i) {
        const Point& p = poly[i];
        const Point& q = poly[(i + 1) % poly.size()];
        sum += cross(p, q);
    }
    return sum < 0;  // negative area => clockwise
}

void ensure_ccw(vector<Point>& poly) {
    if (is_clockwise(poly)) {
        reverse(poly.begin() + 1, poly.end());
    }
}

// Generate a strictly convex n‑gon with vertices in CCW order.
// The points are in the range [0,max_val].  The algorithm samples random points
// until the convex hull has exactly n vertices and then orients it CCW.
vector<Point> random_convex(int n, ll max_val, mt19937_64& rng) {
    while (true) {
        vector<Point> pts(n);
        for (int i = 0; i < n; ++i) {
            pts[i].x = rng() % (max_val + 1);
            pts[i].y = rng() % (max_val + 1);
        }
        // Compute convex hull (Monotone chain, removes collinear points).
        sort(pts.begin(), pts.end(),
             [](const Point& a, const Point& b) {
                 if (a.x == b.x) return a.y < b.y;
                 return a.x < b.x;
             });
        vector<Point> hull;
        // lower
        for (auto pt : pts) {
            while (hull.size() >= 2 &&
                   cross(sub(hull.back(), hull[hull.size() - 2]),
                        sub(pt, hull.back())) <= 0)
                hull.pop_back();
            hull.push_back(pt);
        }
        // upper
        size_t t = hull.size() + 1;
        for (int i = (int)pts.size() - 2; i >= 0; --i) {
            auto pt = pts[i];
            while (hull.size() >= t &&
                   cross(sub(hull.back(), hull[hull.size() - 2]),
                        sub(pt, hull.back())) <= 0)
                hull.pop_back();
            hull.push_back(pt);
        }
        if (hull.size() > 1) hull.pop_back(); // duplicate last point

        if ((int)hull.size() == n) {
            // Ensure CCW orientation
            if (is_clockwise(hull)) {
                reverse(hull.begin() + 1, hull.end());
            }
            return hull;
        }
        // otherwise retry
    }
}

vector<Point> regular_polygon(int n, ll R) {
    vector<Point> p(n);
    double step = 2 * acos(-1) / n;
    for (int i = 0; i < n; ++i) {
        double ang = step * i;
        p[i].x = llround(R * cos(ang));
        p[i].y = llround(R * sin(ang));
    }
    return p;
}

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    int T;
    vector<pair<vector<Point>, vector<Point>>> cases;
    if (big) {
        T = 1;
        int n = 200000;
        auto P = regular_polygon(n, 1000000000LL);
        auto Q = regular_polygon(n, 1000000000LL);
        cases.emplace_back(P, Q);
    } else {
        T = rng() % 31 + 20;  // 20..50
        for (int t = 0; t < T; ++t) {
            int nP = rng() % 6 + 3;  // 3..8
            int nQ = rng() % 6 + 3;
            auto P = random_convex(nP, 10LL, rng);
            auto Q = random_convex(nQ, 10LL, rng);
            // Random translation of Q to get varied distances
            ll dx = rng() % 11 - 5;  // -5..5
            ll dy = rng() % 11 - 5;
            for (auto& pt : Q) {
                pt.x += dx;
                pt.y += dy;
            }
            cases.emplace_back(P, Q);
        }
    }

    printf("%d\n", T);
    for (auto& cas : cases) {
        printf("\n");
        const auto& P = cas.first;
        const auto& Q = cas.second;
        printf("%d %d\n", (int)P.size(), (int)Q.size());
        for (auto& p : P) printf("%lld %lld\n", p.x, p.y);
        for (auto& q : Q) printf("%lld %lld\n", q.x, q.y);
    }
    return 0;
}
