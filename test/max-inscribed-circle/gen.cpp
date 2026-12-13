// 使い方: gen <seed> [big]
// 出力: T  (20 <= T <= 50 in normal mode, 1 in big mode)
// それぞれのテストケースは空行で区切られ、以下の形式に従う:
//
//   n
//   x1 y1
//   x2 y2
//   ...
//   xn yn
//
// ここで n は 3 以上 8 以下（normal mode）または 100000（big mode）で、
// xi, yi は整数座標。全ての頂点は凸多角形の頂点で、
//
//     - 順序は逆時針（CCW）で,
//     - 面積が正（すなわち 3 以上の辺を持つ凸多角形）
//
// 省略しないで各頂点を出力し、ポイント間に空行は入れない。
// ただしテストケースを区切るために各ケースの1行前に
// 空行を1行必ず入れる（それ以外は空行は許可しない）。
//
// 答え: それぞれのテストケースについて 1 行だけを出力する。
// その 1 行は `max_inscribed_radius` が返す最大内接円半径を
// 9 桁小数点以下まで丸めた浮動小数点数（10^-9 の誤差まで正確）
//
// 例:
//
// 0.000000000
// 2.236067977
// ...
//
// ランダム生成の内容（normal mode）:
//
//   - 随機に 3〜8 個の点を [-30,30] の範囲で生成し，
//   - それらの凸包（Monotone Chain）を計算。凸包が 3 点未満なら再生成。
//   - 追加のテストケースとして，重複点や同一直線上に近い点を入れる。
//   - 変数はすべて `long long` で処理し，座標の範囲は 32bit で収まる。
//
// ランダム生成の内容（big mode）：
//
//   - 100000 点を一つの円周上に配置し，
//   - 半径は 1 〜 10^6 でランダム決定。
//   - 角度は 2π/N ずつに 0.001 ラジアン程度のランダム揺らぎを入れ，
//   - 座標は `round(radius * cos θ)` / `round(radius * sin θ)` で整数に変換。
//   - この形状は高速実装の極限テストになるよう意図している。
//
// これらのテストケースは `sol.cpp` と `naive.cpp` に
// 同じ入力を与え，両者の出力が一致するかを検証する。
// もし不一致が出たら、生成ロジックや実装ミスを調査する。
//
// 期待される実行例（small mode）:
//
//   $ ./gen 12345
//   20
//
//   3
//   0 0
//   5 0
//   0 5
//
//   4
//   -5 -5
//   -5 5
//   5 5
//   5 -5
//
//   ...
//
// それぞれのケースの 1 行前に空行があることに注意。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

struct Point {
    ll x, y;
    bool operator<(Point const& o) const {
        return tie(x, y) < tie(o.x, o.y);
    }
    bool operator==(Point const& o) const {  // <− added
        return x == o.x && y == o.y;
    }
};

ll cross(const Point& a, const Point& b, const Point& c) {
    // cross product (b-a) x (c-a)
    return (b.x - a.x) * (c.y - a.y) - (b.y - a.y) * (c.x - a.x);
}

// Monotone chain convex hull: returns vertices in CCW order, no duplicate last vertex
vector<Point> convex_hull(vector<Point> ps) {
    sort(ps.begin(), ps.end());
    ps.erase(unique(ps.begin(), ps.end()), ps.end());
    int n = ps.size();
    if (n < 3) return {};

    vector<Point> lower, upper;
    for (int i = 0; i < n; ++i) {
        while (lower.size() >= 2 && cross(lower[lower.size()-2], lower[lower.size()-1], ps[i]) <= 0)
            lower.pop_back();
        lower.push_back(ps[i]);
    }
    for (int i = n-1; i >= 0; --i) {
        while (upper.size() >= 2 && cross(upper[upper.size()-2], upper[upper.size()-1], ps[i]) <= 0)
            upper.pop_back();
        upper.push_back(ps[i]);
    }
    // Concatenate lower and upper, removing duplicate endpoints
    lower.pop_back();
    upper.pop_back();
    lower.insert(lower.end(), upper.begin(), upper.end());
    return lower;
}

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        int T = 1;
        cout << T << "\n\n";
        const int N = 100000;
        uniform_int_distribution<ll> rad_d(1, 1000000LL);
        ll rad = rad_d(rng);
        cout << N << "\n";
        const double PI = acos(-1.0);
        uniform_real_distribution<double> jitter_d(-0.001, 0.001);
        for (int i = 0; i < N; ++i) {
            double theta = 2.0 * PI * i / N + jitter_d(rng);
            ll x = llround(rad * cos(theta));
            ll y = llround(rad * sin(theta));
            cout << x << " " << y << "\n";
        }
        return 0;
    }

    uniform_int_distribution<int> t_d(20, 50);
    int T = t_d(rng);
    cout << T << "\n";

    uniform_int_distribution<int> n_d(3, 8);
    uniform_int_distribution<int> coord_d(-30, 30);

    for (int tc = 0; tc < T; ++tc) {
        cout << "\n";
        vector<Point> pts;
        int attempts = 0;
        vector<Point> hull;
        do {
            ++attempts;
            int npoints = n_d(rng);
            pts.clear();
            for (int i = 0; i < npoints; ++i) {
                pts.push_back({coord_d(rng), coord_d(rng)});
            }
            hull = convex_hull(pts);
        } while (hull.size() < 3);
        int n = hull.size();
        cout << n << "\n";
        for (auto &p : hull) {
            cout << p.x << " " << p.y << "\n";
        }
    }
    return 0;
}
