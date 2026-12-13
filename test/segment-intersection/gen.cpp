// 使い方: gen <seed> [big]
// 出力: T / 各ケースには空行が1行含まれ、次の形式に従う:
//   N                     (線分の数)
//   N 行の "x1 y1 x2 y2"  (各線分の端点; 端点は同一でない)
//   big モードでは T=1、N=200000、座標は 0..1e9 の範囲で生成する。
//   (大規模ケースは時間計測に使用。)
//
// 答え: 各ケースごとに 1(交差あり) / 0(交差なし) を1行ずつ出力する。
//   例えば:
//
//   0
//   1
//   0
//
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc >= 3 && string(argv[2]) == "big");

    if (big) {
        const int N = 200000;
        cout << 1 << "\n\n";
        cout << N << "\n";
        for (int i = 0; i < N; ++i) {
            long long x = i;                       // 0 … 199999
            long long y1 = rng() % 1000000000;     // 0 … 999999999
            long long y2 = y1 + 1;
            if (y2 > 1000000000LL) y2 = 1000000000LL;
            cout << x << " " << y1 << " " << x << " " << y2 << "\n";
        }
        return 0;
    }

    const int T = 30;
    cout << T << "\n";
    for (int t = 0; t < T; ++t) {
        cout << "\n";                       // empty line before every case

        int N = rng() % 9;                  // 0 … 8
        bool noIntersectCase = (rng() % 2 == 0); // about half no intersection

        vector<array<long long,4>> segs;
        segs.reserve(N);

        if (noIntersectCase) {              // generate pairwise disjoint segments
            long long x_gap = 20;
            for (int i = 0; i < N; ++i) {
                long long x = i * x_gap;
                long long y1 = rng() % 10;
                long long y2 = y1 + 1 + rng() % 10; // ensure y2 > y1
                segs.push_back({x, y1, x, y2});     // vertical segment, no overlap
            }
        } else {                             // random segments, may intersect
            for (int i = 0; i < N; ++i) {
                long long x1 = rng() % 10;
                long long y1 = rng() % 10;
                long long x2 = rng() % 10;
                long long y2 = rng() % 10;
                while (x1 == x2 && y1 == y2) { // ensure distinct endpoints
                    x2 = rng() % 10;
                    y2 = rng() % 10;
                }
                segs.push_back({x1, y1, x2, y2});
            }
        }

        cout << N << "\n";
        for (auto& s : segs) {
            cout << s[0] << ' ' << s[1] << ' ' << s[2] << ' ' << s[3] << "\n";
        }
    }
    return 0;
}
