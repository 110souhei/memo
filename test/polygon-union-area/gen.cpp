// test/polygon-union-area/gen.cpp
// 使い方: gen <seed> [big]
// 出力: T  (テストケース数)  
//   各ケースの前には必ず 1 行の空行が入る。空行以外に余計な空白行は出力しない。  
//   ケースのフォーマットは次の通り：
//     N                            (多角形の個数, 1..4, big モードなら 100)
//     V                            (1 つ目の多角形の頂点数, 3..6, big モードなら 20)
//     x1 y1
//     x2 y2
//     ...
//     xV yV                        (V 行の整数座標, -10..10 もしくは [-1e9,1e9], big なら)
//
//   N 個すべての多角形について上記を繰り返す。  
//   big モードでは T=1，N=100，V=20 の 100 個の多角形がそれぞれ 20 頂点を持つ。  
//
// 答え: 各ケースごとに 1 行に多角形集合の面積（重なりを除く）を 9 桁の小数点付きで出力する。  

#include <bits/stdc++.h>
using namespace std;

long double PI = acosl(-1.0L);

vector<pair<long long,long long>> random_polygon(int V, long long limit, mt19937_64 &rng) {
    // Random center inside the box
    uniform_int_distribution<long long> center_dist(-limit/2, limit/2);
    long long cx = center_dist(rng);
    long long cy = center_dist(rng);
    // Random radius that keeps points roughly inside the box
    uniform_int_distribution<long long> radius_dist(1, limit/4);
    long long r = radius_dist(rng);
    vector<pair<long long,long long>> poly;
    poly.reserve(V);
    for (int i = 0; i < V; ++i) {
        long double ang = 2.0L * PI * i / V;
        long double x = cx + r * cosl(ang);
        long double y = cy + r * sinl(ang);
        poly.emplace_back(llround(x), llround(y));
    }
    return poly;
}

int main(int argc, char**argv) {
    if (argc < 2) return 0;               // no seed → nothing to generate
    unsigned long long seed = stoull(argv[1]);
    bool big = (argc >= 3 && string(argv[2]) == "big");
    mt19937_64 rng(seed);

    int T = big ? 1 : 10;                  // number of test cases
    cout << T << '\n';

    for (int tc = 0; tc < T; ++tc) {
        cout << '\n';                      // blank line before each case

        int N = big ? 100 : uniform_int_distribution<int>(1, 4)(rng);
        cout << N << '\n';
        for (int i = 0; i < N; ++i) {
            int V = big ? 20 : uniform_int_distribution<int>(3, 6)(rng);
            cout << V << '\n';
            long long limit = big ? 1000000000LL : 10LL;
            auto poly = random_polygon(V, limit, rng);
            for (auto [x, y] : poly)
                cout << x << ' ' << y << '\n';
        }
    }
    return 0;
}
