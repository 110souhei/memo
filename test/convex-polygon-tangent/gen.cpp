// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   N Q          (凸多角形の頂点数 N とクエリ数 Q)
//   N 行の "x y" (凸多角形の頂点を CCW 順に列挙, 座標は整数)
//   Q 行の "x y" (クエリ点)  
//   big モードでは T=1、N=Q=200000、座標は -1e9..1e9 の範囲で生成する。  
//
// 答え: 各クエリに対し「i j」が 1 行出力される。i と j は 0 から始まる頂点インデックスで、  
// それぞれ左接線点と右接線点を表す。(i ≠ j と保証される)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
using pii = pair<ll,ll>;

inline __int128 cross(const pii& o, const pii& a, const pii& b) {
    return (__int128)(a.first - o.first) * (b.second - o.second)
         - (__int128)(a.second - o.second) * (b.first - o.first);
}

// Convex hull (Monotone chain), returns CCW order, no collinear points on edges
vector<pii> convex_hull(vector<pii> pts) {
    sort(pts.begin(), pts.end());
    pts.erase(unique(pts.begin(), pts.end()), pts.end());
    if (pts.size() <= 1) return pts;
    vector<pii> lower, upper;
    for (auto& p : pts) {
        while (lower.size() >= 2 &&
               cross(lower[lower.size()-2], lower[lower.size()-1], p) <= 0)
            lower.pop_back();
        lower.push_back(p);
    }
    for (int i = (int)pts.size() - 1; i >= 0; --i) {
        auto& p = pts[i];
        while (upper.size() >= 2 &&
               cross(upper[upper.size()-2], upper[upper.size()-1], p) <= 0)
            upper.pop_back();
        upper.push_back(p);
    }
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

// Generate a random convex polygon with 3..8 vertices
vector<pii> gen_small_polygon(mt19937_64& rng) {
    uniform_int_distribution<int> num_pts{5, 12};
    uniform_int_distribution<int> coord{-20, 20};
    while (true) {
        vector<pii> pts;
        int m = num_pts(rng);
        for (int i = 0; i < m; ++i) {
            pts.emplace_back(coord(rng), coord(rng));
        }
        auto hull = convex_hull(pts);
        if (hull.size() >= 3 && hull.size() <= 8) return hull;
    }
}

// Generate a random point outside a given polygon
pii gen_outside_point(const vector<pii>& poly, mt19937_64& rng) {
    ll minX = poly[0].first, maxX = poly[0].first;
    ll minY = poly[0].second, maxY = poly[0].second;
    for (auto& p : poly) {
        minX = min(minX, p.first);
        maxX = max(maxX, p.first);
        minY = min(minY, p.second);
        maxY = max(maxY, p.second);
    }
    uniform_int_distribution<int> side{0, 3};
    int s = side(rng);
    ll x, y;
    switch (s) {
        case 0: // left
            x = minX - 5;
            y = uniform_int_distribution<ll>(minY - 5, maxY + 5)(rng);
            break;
        case 1: // right
            x = maxX + 5;
            y = uniform_int_distribution<ll>(minY - 5, maxY + 5)(rng);
            break;
        case 2: // bottom
            y = minY - 5;
            x = uniform_int_distribution<ll>(minX - 5, maxX + 5)(rng);
            break;
        default: // top
            y = maxY + 5;
            x = uniform_int_distribution<ll>(minX - 5, maxX + 5)(rng);
            break;
    }
    return {x, y};
}

// Big case: N=Q=200000
void gen_big_case(mt19937_64& rng) {
    const int N = 200000;
    const int Q = 200000;
    const long double PI = acosl(-1.0L);
    const ll R = 1000000000LL;
    vector<pii> poly;
    poly.reserve(N);
    for (int i = 0; i < N; ++i) {
        long double ang = 2.0L * PI * i / N;
        ll x = llround(R * cosl(ang));
        ll y = llround(R * sinl(ang));
        poly.emplace_back(x, y);
    }
    printf("%d\n", 1);
    printf("\n");
    printf("%d %d\n", N, Q);
    for (auto& p : poly) {
        printf("%lld %lld\n", p.first, p.second);
    }
    uniform_int_distribution<ll> yr(-1000000000LL, 1000000000LL);
    for (int i = 0; i < Q; ++i) {
        // Choose point far left outside
        ll x = -2000000000LL;
        ll y = yr(rng);
        printf("%lld %lld\n", x, y);
    }
}

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        gen_big_case(rng);
        return 0;
    }
    uniform_int_distribution<int> T_dist{20, 50};
    int T = T_dist(rng);
    printf("%d\n", T);
    // Special case: triangle with query at extension of an edge
    {
        printf("\n");
        vector<pii> tri{{0,0},{5,0},{2,5}};
        int Q = 2;
        printf("%zu %d\n", tri.size(), Q);
        for (auto& p : tri) printf("%lld %lld\n", p.first, p.second);
        printf("%lld %lld\n", -1, 0); // outside on extension of edge (0,0)-(5,0)
        printf("%lld %lld\n", 10, 10); // arbitrary outside point
    }
    // Generate remaining random cases
    uniform_int_distribution<int> n_dist{3, 8};
    uniform_int_distribution<int> q_dist{1, 6};
    for (int tc = 1; tc < T; ++tc) {
        printf("\n");
        int n = n_dist(rng);
        int q = q_dist(rng);
        auto poly = gen_small_polygon(rng);
        // adjust n to actual hull size
        n = poly.size();
        printf("%d %d\n", n, q);
        for (auto& p : poly) printf("%lld %lld\n", p.first, p.second);
        for (int i = 0; i < q; ++i) {
            auto qp = gen_outside_point(poly, rng);
            printf("%lld %lld\n", qp.first, qp.second);
        }
    }
    return 0;
}
