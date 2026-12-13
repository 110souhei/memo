// test/minkowski-sum/gen.cpp
// 使い方: gen <seed> [big]
// 出力: T / 各ケースは空行で区切られ、以下の形式である:
//   n1 n2                     (各凸多角形の頂点数)
//   n1 行 "x y"               (凸多角形Pの頂点を CCW 順に列挙, 座標は整数)
//   n2 行 "x y"               (凸多角形Qの頂点を CCW 順に列挙)
//   ただし空行以外に空白行はない。座標は |x|,|y| ≤ 1e9 である。
//   big モードでは T=1、n1=n2=200000、座標は -1e9 .. 1e9 の範囲で生成。
//   すべての多角形は CCW、最低3頂点、連続する3点が線形でないこと (strict convex) を満たす。
//
// 答え: 各テストケースごとに
//   L
//   L 行 "x y"              (Minkowski 和の多角形, CCW 順で最も低い左の頂点から開始, 連続する3点が線形でない)
//   (ケース間に空行は出力しない)
//
// 例 (1ケースの答え):
//   5
//   1 2
//   3 4
//   5 6
//   7 8
//   9 10
//

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

mt19937_64 rng(0);

struct Point {
    ll x, y;
    bool operator<(Point const& other) const {
        if (x != other.x) return x < other.x;
        return y < other.y;
    }
    bool operator==(Point const& other) const { return x == other.x && y == other.y; }
};

static __int128 cross(Point const& o, Point const& a, Point const& b) {
    return (__int128)(a.x - o.x) * (b.y - o.y) - (__int128)(a.y - o.y) * (b.x - o.x);
}

// convex hull, strictly convex, CCW, starting from lowest-leftmost vertex
vector<Point> convex_hull(vector<Point> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;
    vector<Point> lower, upper;
    for (auto const& p : pts) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower[lower.size()-1], p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = (int)pts.size()-1; i >= 0; --i) {
        Point const& p = pts[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper[upper.size()-1], p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    vector<Point> hull = lower;
    hull.insert(hull.end(), upper.begin(), upper.end());
    return hull;
}

// Rotate hull so that it starts at the lowest-leftmost vertex
static void rotate_to_lowest_leftmost(vector<Point>& V) {
    if (V.empty()) return;
    int idx = 0;
    for (int i = 1; i < (int)V.size(); ++i) {
        if (V[i].y < V[idx].y || (V[i].y == V[idx].y && V[i].x < V[idx].x))
            idx = i;
    }
    if (idx == 0) return;
    vector<Point> tmp;
    tmp.reserve(V.size());
    tmp.insert(tmp.end(), V.begin()+idx, V.end());
    tmp.insert(tmp.end(), V.begin(), V.begin()+idx);
    V.swap(tmp);
}

// generate a random convex polygon with n vertices, coordinates within [-1e9,1e9]
vector<Point> gen_small_polygon(int n, ll maxC) {
    while (true) {
        vector<Point> pts;
        pts.reserve(n);
        for (int i = 0; i < n; ++i) {
            ll x = (ll)((rng() % (2*maxC+1)) - maxC);
            ll y = (ll)((rng() % (2*maxC+1)) - maxC);
            pts.push_back({x, y});
        }
        vector<Point> hull = convex_hull(pts);
        if ((int)hull.size() == n) return hull;
    }
}

// hash for unordered_set of pairs
struct PairHash {
    size_t operator()(const pair<ll,ll>& p) const noexcept {
        return hash<long long>()((p.first << 32) ^ p.second);
    }
};

// generate a large convex polygon with n vertices on a circle (strictly convex)
vector<Point> gen_large_polygon(int n) {
    const double PI = acos(-1.0);
    const ll R = 1000000000LL;
    const double EPS = 1e-8;
    vector<Point> res;
    res.reserve(n);
    unordered_set<pair<ll,ll>, PairHash> seen;
    while ((int)res.size() < n) {
        int idx = (int)res.size();
        double base = 2 * PI * idx / n;
        double offset = ((double)rng() / rng.max() - 0.5) * EPS;
        double ang = base + offset;
        ll x = llround(R * cos(ang));
        ll y = llround(R * sin(ang));
        pair<ll,ll> key = {x, y};
        if (seen.emplace(key).second) {
            res.push_back({x, y});
        }
    }
    return res;
}

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    rng.seed(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    int T;
    vector<pair<vector<Point>, vector<Point>>> cases; // pair of polygons
    if (big) {
        T = 1;
        int n = 200000;
        cases.emplace_back(gen_large_polygon(n), gen_large_polygon(n));
    } else {
        T = (int)(rng() % 31 + 20); // 20..50
        for (int t = 0; t < T; ++t) {
            int n1 = (int)(rng() % 6 + 3); // 3..8
            int n2 = (int)(rng() % 6 + 3);
            cases.emplace_back(gen_small_polygon(n1, 10), gen_small_polygon(n2, 10));
        }
    }

    cout << T << "\n";
    for (auto const& p : cases) {
        cout << "\n";
        cout << p.first.size() << " " << p.second.size() << "\n";
        for (auto const& pt : p.first) cout << pt.x << " " << pt.y << "\n";
        for (auto const& pt : p.second) cout << pt.x << " " << pt.y << "\n";
    }
    return 0;
}
