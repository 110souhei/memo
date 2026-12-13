// test/circle-union-area/gen.cpp
// 使い方: gen <seed> [big]
// 出力: <the format described below>
//   - 1 行目にケース数 T を出力
//   - 各ケースについて
//     - 空行 1 行（cin は空白をスキップする）
//     - N          (円の数、1≦N≦6 で small、N=2000 で big)
//     - N 行 "x y r" (整数座標と整数半径。小さいケースでは -10〜10, r 1〜8 で、big モードでは -1e9〜1e9、r 1〜1e9)
// 答え:
//   - 各ケースに対して
//     - 1 行で円集合の面積を 9 桁小数で出力
//     - N >= 2 の場合はその次の 1 行で最初の 2 円の交差面積を 9 桁小数で出力
//   (sol.cpp と naive.cpp はこの仕様に従って入力を読み取り、
//    それぞれ circle_union_area と circle_intersection_area を呼び出し、
//    上記のように 1 行ずつ出力する。)

#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        const int T = 1;
        cout << T << '\n';
        cout << '\n';  // blank line before the case

        const int N = 2000;
        cout << N << '\n';

        uniform_int_distribution<ll> coordDistr(-1000000000LL, 1000000000LL);
        uniform_int_distribution<ll> radDistr(1LL, 1000000000LL);
        for (int i = 0; i < N; ++i) {
            ll x = coordDistr(rng);
            ll y = coordDistr(rng);
            ll r = radDistr(rng);
            cout << x << ' ' << y << ' ' << r << '\n';
        }
        return 0;
    }

    uniform_int_distribution<int> Tdist(20, 50);
    int T = Tdist(rng);
    cout << T << '\n';

    uniform_int_distribution<int> Ndistr(1, 6);
    uniform_int_distribution<int> coordSmall(-10, 10);
    uniform_int_distribution<int> radSmall(1, 8);

    for (int tc = 0; tc < T; ++tc) {
        cout << '\n';  // blank line before the case

        int N = Ndistr(rng);
        cout << N << '\n';

        vector<ll> xs(N), ys(N), rs(N);
        for (int i = 0; i < N; ++i) {
            xs[i] = coordSmall(rng);
            ys[i] = coordSmall(rng);
            rs[i] = radSmall(rng);
        }

        // Introduce duplicates with ~30% probability per circle
        uniform_real_distribution<double> prob(0.0, 1.0);
        for (int i = 0; i < N; ++i) {
            if (prob(rng) < 0.3) {
                int j = uniform_int_distribution<int>(0, N - 1)(rng);
                if (j != i) {
                    xs[i] = xs[j];
                    ys[i] = ys[j];
                    rs[i] = rs[j];
                }
            }
        }

        // Introduce nested circles with ~20% probability per circle
        for (int i = 0; i < N; ++i) {
            if (prob(rng) < 0.2) {
                int j = uniform_int_distribution<int>(0, N - 1)(rng);
                if (j != i && rs[j] > 1) {
                    xs[i] = xs[j];
                    ys[i] = ys[j];
                    rs[i] = uniform_int_distribution<int>(1, rs[j] - 1)(rng);
                }
            }
        }

        for (int i = 0; i < N; ++i) {
            cout << xs[i] << ' ' << ys[i] << ' ' << rs[i] << '\n';
        }
    }
    return 0;
}
