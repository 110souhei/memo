// 使い方: naive <input> → 出力は gen.cpp の答えと同じ
#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using i128 = __int128_t;

struct Pt { ll x, y; };
inline i128 cross(const Pt& a, const Pt& b, const Pt& c) {
    // cross of AB x AC
    return (i128)(b.x - a.x) * (c.y - a.y) - (i128)(b.y - a.y) * (c.x - a.x);
}
inline i128 dot(const Pt& a, const Pt& b) {
    return (i128)a.x * b.x + (i128)a.y * b.y;
}

// monotone chain: returns hull vertices in CCW order, no collinear interior points
vector<Pt> convex_hull(vector<Pt> pts) {
    if (pts.empty()) return {};
    sort(pts.begin(), pts.end(), [](const Pt& a, const Pt& b) {
        if (a.x != b.x) return a.x < b.x;
        return a.y < b.y;
    });
    pts.erase(unique(pts.begin(), pts.end(), [](const Pt& a, const Pt& b){return a.x==b.x&&a.y==b.y;}), pts.end());
    int n = pts.size();
    if (n <= 2) return pts;
    vector<Pt> lower, upper;
    for (int i = 0; i < n; ++i) {
        while (lower.size() >= 2 && cross(lower[lower.size()-2], lower.back(), pts[i]) <= 0)
            lower.pop_back();
        lower.push_back(pts[i]);
    }
    for (int i = n-1; i >= 0; --i) {
        while (upper.size() >= 2 && cross(upper[upper.size()-2], upper.back(), pts[i]) <= 0)
            upper.pop_back();
        upper.push_back(pts[i]);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

int contains(const vector<Pt>& hull, const Pt& q) {
    int m = hull.size();
    if (m == 0) return 0;
    if (m == 1) {
        return (q.x == hull[0].x && q.y == hull[0].y) ? 1 : 0;
    }
    if (m == 2) {
        // on segment?
        i128 cr = cross(hull[0], hull[1], q);
        if (cr != 0) return 0;
        // check between
        i128 dot1 = dot({q.x - hull[0].x, q.y - hull[0].y}, {hull[1].x - hull[0].x, hull[1].y - hull[0].y});
        i128 dot2 = dot({q.x - hull[1].x, q.y - hull[1].y}, {hull[0].x - hull[1].x, hull[0].y - hull[1].y});
        return (dot1 >= 0 && dot2 >= 0) ? 1 : 0;
    }
    // Polygon
    bool on_boundary = false;
    for (int i = 0; i < m; ++i) {
        int j = (i+1)%m;
        i128 cr = cross(hull[i], hull[j], q);
        if (cr < 0) return 0;              // outside
        if (cr == 0) {                     // check if on segment
            i128 dot1 = dot({q.x - hull[i].x, q.y - hull[i].y}, {hull[j].x - hull[i].x, hull[j].y - hull[i].y});
            i128 dot2 = dot({q.x - hull[j].x, q.y - hull[j].y}, {hull[i].x - hull[j].x, hull[i].y - hull[j].y});
            if (dot1 >= 0 && dot2 >= 0) on_boundary = true;
        }
    }
    return on_boundary ? 1 : 2;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int Q;
        cin >> Q;
        vector<Pt> all;
        for (int i = 0; i < Q; ++i) {
            int type;
            cin >> type;
            if (type == 1) {
                ll x, y;
                cin >> x >> y;
                all.push_back({x, y});
            } else if (type == 2) {
                ll x, y;
                cin >> x >> y;
                vector<Pt> hull = convex_hull(all);
                int ans = contains(hull, {x, y});
                cout << ans << "\n";
            } else { // type 3
                vector<Pt> hull = convex_hull(all);
                cout << (int)hull.size() << "\n";
            }
        }
    }
    return 0;
}
