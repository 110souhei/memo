// 使い方: gen <seed>
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   op            (1: tangent_points, 2: circle_intersection, 3: common_tangents)
//   ...           (具体的なデータは op によって決まる)
//
//   tangent_points:
//     二行目: px py               (点 p の座標)
//     三行目: cx cy r             (円の中心と半径)
//
//   circle_intersection:
//     二行目: cx1 cy1 r1           (円 a)
//     三行目: cx2 cy2 r2           (円 b)
//
//   common_tangents:
//     二行目: cx1 cy1 r1           (円 a)
//     三行目: cx2 cy2 r2           (円 b)
//
// 答え: 各ケースに対して sol.cpp と naive.cpp が同じフォーマットで
//   1 行目: 点の個数 (0〜2) もしくは線の個数 (0〜4)
//   後続行: 座標 (小数点以下 6 桁, ラウンドして 0 は 0.000000 になる)
//   順序は固定: 点は x, y の昇順で、common_tangents では (x1,y1,x2,y2)
//   を (x1,y1) を基準に昇順にソート
//
// 例 (tangent_points の出力)
//   2
//   3.000000 4.000000
//   5.000000 -2.000000
//
// 乱数生成は mt19937_64 を用い、seed(argv[1]) で初期化する。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ---------- ランダム ユーティリティ ----------
static mt19937_64 rng;
static int rnd_int(int a, int b) { return uniform_int_distribution<int>(a, b)(rng); }

// ---------- ケースデータ ----------
struct Case {
    int op;                     // 1,2,3
    vector<double> vals;        // 2+3または3+3 etc.
};

int main(int argc, char** argv) {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    long long seed = atoll(argv[1]);
    rng.seed(seed);

    vector<Case> cases;

    // ---------- 小さな固定ケース ----------
    // op 1: tangent_points
    cases.push_back({1, { -5.0, -5.0, 0.0, 0.0, 5.0 }});
    cases.push_back({1, { 5.0, 0.0, 0.0, 0.0, 5.0 }});
    cases.push_back({1, { 0.0, 0.0, 0.0, 0.0, 5.0 }});
    cases.push_back({1, { 0.0, 0.0, 0.0, 0.0, 5.0 }});
    // op 1: large values
    cases.push_back({1, { 1000000001.0, 1000000000.0, 1000000000.0, 1000000000.0, 1000000000.0 }});

    // op 2: circle_intersection
    cases.push_back({2, { 0.0, 0.0, 3.0, 10.0, 0.0, 2.0 }});
    cases.push_back({2, { 0.0, 0.0, 3.0, 6.0, 0.0, 3.0 }});
    cases.push_back({2, { 0.0, 0.0, 5.0, 4.0, 0.0, 5.0 }});
    cases.push_back({2, { 0.0, 0.0, 5.0, 1.0, 0.0, 4.0 }});
    cases.push_back({2, { 0.0, 0.0, 5.0, 1.0, 0.0, 1.0 }});
    cases.push_back({2, { 0.0, 0.0, 5.0, 0.0, 0.0, 3.0 }});
    cases.push_back({2, { 0.0, 0.0, 5.0, 0.0, 0.0, 5.0 }});
    // op 2: large values
    cases.push_back({2, { 0.0, 0.0, 1e6, 2000000.0, 0.0, 1e6 }});

    // op 3: common_tangents
    cases.push_back({3, { 0.0, 0.0, 3.0, 10.0, 0.0, 2.0 }});
    cases.push_back({3, { 0.0, 0.0, 3.0, 6.0, 0.0, 3.0 }});
    cases.push_back({3, { 0.0, 0.0, 5.0, 4.0, 0.0, 5.0 }});
    cases.push_back({3, { 0.0, 0.0, 5.0, 1.0, 0.0, 4.0 }});
    cases.push_back({3, { 0.0, 0.0, 5.0, 1.0, 0.0, 1.0 }});
    cases.push_back({3, { 0.0, 0.0, 5.0, 0.0, 0.0, 3.0 }});
    cases.push_back({3, { 0.0, 0.0, 5.0, 0.0, 0.0, 5.0 }});
    // op 3: large values
    cases.push_back({3, { 0.0, 0.0, 1e6, 3000000.0, 0.0, 1e6 }});

    // ---------- ランダムケース ----------
    // op 1
    for (int i = 0; i < 1; ++i) {
        double px = rnd_int(-10, 10);
        double py = rnd_int(-10, 10);
        double cx = rnd_int(-10, 10);
        double cy = rnd_int(-10, 10);
        double r  = rnd_int(1, 8);
        cases.push_back({1, {px, py, cx, cy, r}});
    }
    // op 2
    for (int i = 0; i < 1; ++i) {
        double cx1 = rnd_int(-10, 10);
        double cy1 = rnd_int(-10, 10);
        double r1  = rnd_int(1, 8);
        double cx2 = rnd_int(-10, 10);
        double cy2 = rnd_int(-10, 10);
        double r2  = rnd_int(1, 8);
        cases.push_back({2, {cx1, cy1, r1, cx2, cy2, r2}});
    }
    // op 3
    for (int i = 0; i < 1; ++i) {
        double cx1 = rnd_int(-10, 10);
        double cy1 = rnd_int(-10, 10);
        double r1  = rnd_int(1, 8);
        double cx2 = rnd_int(-10, 10);
        double cy2 = rnd_int(-10, 10);
        double r2  = rnd_int(1, 8);
        cases.push_back({3, {cx1, cy1, r1, cx2, cy2, r2}});
    }

    // ---------- 出力 ----------
    cout << cases.size() << "\n";
    cout.setf(ios::fixed);
    cout << setprecision(6);

    for (auto &c : cases) {
        cout << "\n";
        cout << c.op << "\n";
        if (c.op == 1) { // tangent_points
            cout << c.vals[0] << " " << c.vals[1] << "\n";
            cout << c.vals[2] << " " << c.vals[3] << " " << c.vals[4] << "\n";
        } else if (c.op == 2) { // circle_intersection
            cout << c.vals[0] << " " << c.vals[1] << " " << c.vals[2] << "\n";
            cout << c.vals[3] << " " << c.vals[4] << " " << c.vals[5] << "\n";
        } else if (c.op == 3) { // common_tangents
            cout << c.vals[0] << " " << c.vals[1] << " " << c.vals[2] << "\n";
            cout << c.vals[3] << " " << c.vals[4] << " " << c.vals[5] << "\n";
        }
    }

    return 0;
}
