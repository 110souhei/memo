// 使い方: gen <seed> [big]
// 出力: <T> / 各ケースに対して１行の空白行と以下を出力する:
//   cx cy r n               (円の中心、半径、ポリゴンの頂点数)
//   n 行:   x y              (ポリゴンの頂点座標、整数、角度順に並べた星形単純多角形)
//   big モードでは T=1, cx,cy,r は -1e9 … 1e9、n は 200000
//
// ここで生成する座標はすべて整数で、cx,cy,r は整数、n は整数。
// 小さなケースでは cx,cy は -10 … 10、r は 1 … 12、n は 0 … 8 で、
// 3 ≦ n < 8 の星形多角形が多い。ランダムに「円が多角形の内部・外部・接触」
// になるようなケースを挿入する。大きいケースは 2×10^5 の頂点を持つ星形単純
//  多角形で、計算量上限を満たすように作られる。
//
// 答え: 各ケースごとに交差面積を小数点以下9桁で１行ずつ出力する。
//   例:
//     12.345678901
//     0.000000000
//
// ここで sol.cpp は入力を読み取り、
// Geometry/circle-polygon-intersection.hpp の
// circle_polygon_area を呼び、結果を出力する。
// naive.cpp は同じ入力を読み取り、同じ計算を
// 細かい分割と重叠を積分で求め、答えも 9 桁で出力する。
// 生成した入力で両者が同じ結果になることを検証する。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;
constexpr double PI = acos(-1.0);

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    // big mode
    if (argc > 2 && string(argv[2]) == "big") {
        const int T = 1;
        cout << T << "\n";
        cout << "\n"; // blank line before case
        uniform_int_distribution<ll> coord_dist(-1000000000LL, 1000000000LL);
        uniform_int_distribution<ll> r_dist(1LL, 1000000000LL);
        ll cx = coord_dist(rng);
        ll cy = coord_dist(rng);
        ll r = r_dist(rng);
        const int n = 200000;
        cout << cx << " " << cy << " " << r << " " << n << "\n";

        double two_pi = 2.0 * PI;
        // use a large fixed radial distance close to 1e9 to make the polygon
        // far from the circle so that the intersection area is non‑trivial
        ll max_rad = 1500000000LL; // 1.5e9
        ll min_rad = 1500000000LL;
        uniform_int_distribution<ll> rad_dist(min_rad, max_rad);
        for (int i = 0; i < n; ++i) {
            double ang = two_pi * i / n;
            ll rad = rad_dist(rng);
            double x = cx + rad * cos(ang);
            double y = cy + rad * sin(ang);
            ll xi = llround(x);
            ll yi = llround(y);
            cout << xi << " " << yi << "\n";
        }
        return 0;
    }

    // small mode
    uniform_int_distribution<int> T_dist(20, 50);
    int T = T_dist(rng);
    cout << T << "\n";

    uniform_int_distribution<int> small_coord(-10, 10);
    uniform_int_distribution<int> radius_small(1, 12);
    uniform_int_distribution<int> polygon_size(3, 8);
    uniform_int_distribution<int> degenerate_size(0, 2);
    uniform_int_distribution<int> case_type(0, 2); // 0: circle inside, 1: poly inside, 2: intersect

    for (int tc = 0; tc < T; ++tc) {
        cout << "\n"; // blank line before each case

        int type = case_type(rng);
        ll cx = small_coord(rng);
        ll cy = small_coord(rng);
        int n;
        ll r;
        vector<pair<ll, ll>> verts;

        if (type == 0) { // circle completely inside polygon
            r = radius_small(rng);
            n = polygon_size(rng);
            vector<pair<double, int>> data;
            for (int i = 0; i < n; ++i) {
                double ang = uniform_real_distribution<double>(0, 2 * PI)(rng);
                int rad = uniform_int_distribution<int>(r + 1, r + 10)(rng);
                data.push_back({ang, rad});
            }
            sort(data.begin(), data.end(),
                 [](const auto& a, const auto& b) { return a.first < b.first; });
            for (auto [ang, rad] : data) {
                double x = cx + rad * cos(ang);
                double y = cy + rad * sin(ang);
                ll xi = llround(x);
                ll yi = llround(y);
                verts.emplace_back(xi, yi);
            }
        } else if (type == 1) { // polygon completely inside circle
            n = polygon_size(rng);
            vector<pair<double, int>> data;
            for (int i = 0; i < n; ++i) {
                double ang = uniform_real_distribution<double>(0, 2 * PI)(rng);
                int rad = uniform_int_distribution<int>(1, 10)(rng);
                data.push_back({ang, rad});
            }
            sort(data.begin(), data.end(),
                 [](const auto& a, const auto& b) { return a.first < b.first; });
            int max_rad = 0;
            for (auto [ang, rad] : data) {
                if (rad > max_rad) max_rad = rad;
            }
            int add = uniform_int_distribution<int>(1, 10)(rng);
            r = max_rad + add;
            for (auto [ang, rad] : data) {
                double x = cx + rad * cos(ang);
                double y = cy + rad * sin(ang);
                ll xi = llround(x);
                ll yi = llround(y);
                verts.emplace_back(xi, yi);
            }
        } else { // partial intersection
            r = uniform_int_distribution<int>(5, 15)(rng);
            n = polygon_size(rng);
            vector<pair<double, int>> data;
            for (int i = 0; i < n; ++i) {
                double ang = uniform_real_distribution<double>(0, 2 * PI)(rng);
                int rad = uniform_int_distribution<int>(1, 25)(rng);
                data.push_back({ang, rad});
            }
            sort(data.begin(), data.end(),
                 [](const auto& a, const auto& b) { return a.first < b.first; });
            for (auto [ang, rad] : data) {
                double x = cx + rad * cos(ang);
                double y = cy + rad * sin(ang);
                ll xi = llround(x);
                ll yi = llround(y);
                verts.emplace_back(xi, yi);
            }
        }

        // Output case
        cout << cx << " " << cy << " " << r << " " << n << "\n";
        for (auto [x, y] : verts) {
            cout << x << " " << y << "\n";
        }
    }

    return 0;
}
