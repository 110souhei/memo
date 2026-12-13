// test/max-points-in-circle/gen.cpp
// 使い方: gen <seed> [big]
// 出力: T / 各ケースについて、以下の手順で入力を生成し出力する。
//   - 空行 1 行（cin は空白をスキップする）
//   - N          (点の数)
//   - N 行 "x y" (整数座標。小さいケースでは -6~6、big モードでは -1e9~1e9)
//   - R          (半径。小さいケースでは 1 から 5 の間で 0.5 刻み、big モードでは 2e9)
// 答え: 各ケースに対して、半径 R の円で覆える点の最大数を 1 行ずつ出力する。
//   (重複点はそれぞれ個別に数えられる)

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

        uniform_int_distribution<ll> distr(-1000000000LL, 1000000000LL);
        for (int i = 0; i < N; ++i) {
            ll x = distr(rng);
            ll y = distr(rng);
            cout << x << ' ' << y << '\n';
        }

        double R = 2000000000.0;
        cout << R << '\n';
        return 0;
    }

    uniform_int_distribution<int> Tdist(20, 50);
    int T = Tdist(rng);
    cout << T << '\n';

    static const vector<double> Roptions = {1.0, 1.5, 2.0, 2.5, 3.0, 3.5, 4.0, 4.5, 5.0};
    uniform_int_distribution<int> Rdistr(0, static_cast<int>(Roptions.size()) - 1); // corrected name
    uniform_int_distribution<int> Xdist(-6, 6);
    uniform_int_distribution<int> Ydist(-6, 6);
    uniform_int_distribution<int> Ndist(1, 10);

    for (int caseId = 0; caseId < T; ++caseId) {
        cout << '\n';                      // blank line before each case
        int N = Ndist(rng);
        cout << N << '\n';

        vector<pair<int,int>> pts;
        pts.reserve(N);
        for (int i = 0; i < N; ++i) {
            int x = Xdist(rng);
            int y = Ydist(rng);
            pts.emplace_back(x, y);
        }

        for (auto &p : pts) {
            cout << p.first << ' ' << p.second << '\n';
        }

        double R = Roptions[Rdistr(rng)];   // corrected variable name
        cout << R << '\n';
    }

    return 0;
}
