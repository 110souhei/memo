// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   N              (点の数)
//   N 行の "x y"   (整数座標, -5≦x,y≦5 で小さいケース, -1e9≦x,y≦1e9 で big モード)
//   ただし空行以外は存在しない。
//   big モードでは T=1、N=3000、座標は -1e9..1e9 の範囲で生成する。
//
// 答え: 各ケースに対し 1 行に N 個の整数を出力する。
//   1 つ目の整数は入力で与えた 1 番目の点が属する凸レイヤー番号
//   (1 から始まる整数) を表す。残りは同様に順序通りに出力する。
//   例えば:
//
//   1 2 1 3
//
//   という出力は、最初の点は第 1 レイヤー、2 番目は第 2 レイヤー、
//   3 番目は第 1 レイヤー、4 番目は第 3 レイヤーに属することを意味する。
//
// ただし、ライブラリの実装によっては同じレイヤー番号が 1 つ
// だけあるケースなど、同一入力に対して別の正しいレイヤー割り当て
// が返る場合はない（凸レイヤーは定義通り一意）。したがって sol.cpp と
// naive.cpp はその数列の正しさを逐次検査するだけでよい。

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

// ------------------------------------------------------------
// 小さいケースの生成
// ------------------------------------------------------------
int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        cout << 1 << "\n\n";
        int N = 3000;
        cout << N << "\n";
        uniform_int_distribution<ll> dist(-(ll)1e9, (ll)1e9);
        for (int i = 0; i < N; ++i) {
            cout << dist(rng) << " " << dist(rng) << "\n";
        }
        return 0;
    }

    uniform_int_distribution<int> tdist(20, 50);
    int T = tdist(rng);
    cout << T << "\n";

    uniform_int_distribution<int> ndist(1, 12);
    uniform_int_distribution<int> typeDist(0, 4);
    const int MIN = -5, MAX = 5;
    auto randCoord = [&]() {
        return (ll)uniform_int_distribution<int>(MIN, MAX)(rng);
    };

    for (int tc = 0; tc < T; ++tc) {
        cout << "\n";
        int N = ndist(rng);
        vector<pair<ll, ll>> pts;
        pts.reserve(N);

        int type = typeDist(rng);
        if (type == 0) { // 全て同じ点
            ll c1 = randCoord(), c2 = randCoord();
            for (int i = 0; i < N; ++i) pts.emplace_back(c1, c2);
        } else if (type == 1) { // 垂直直線
            ll x = randCoord();
            for (int i = 0; i < N; ++i) pts.emplace_back(x, randCoord());
        } else if (type == 2) { // 水平直線
            ll y = randCoord();
            for (int i = 0; i < N; ++i) pts.emplace_back(randCoord(), y);
        } else if (type == 3) { // 多重点
            int uniq = max(1, N / 3);
            for (int i = 0; i < uniq; ++i)
                pts.emplace_back(randCoord(), randCoord());
            for (int i = uniq; i < N; ++i)
                pts.emplace_back(pts[uniform_int_distribution<int>(0, uniq - 1)(rng)]);
        } else { // ランダム散らばり
            for (int i = 0; i < N; ++i)
                pts.emplace_back(randCoord(), randCoord());
        }

        cout << N << "\n";
        for (auto [x, y] : pts) cout << x << " " << y << "\n";
    }
    return 0;
}
