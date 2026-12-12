// 使い方: gen <seed>
// 出力: T / 各ケース「n / 点 n 行」。1 <= n <= 25、座標の絶対値は 10^9 以下
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long a, long long b) { return a + (long long)(rng() % (b - a + 1)); };
    // 半径 65 の円周上の格子点 (偏角の順)
    vector<pair<long long, long long>> on;
    for (int x = -65; x <= 65; x++) {
        for (int y = -65; y <= 65; y++) {
            if (x * x + y * y == 65 * 65) on.push_back({x, y});
        }
    }
    sort(on.begin(), on.end(), [](auto a, auto b) { return atan2(a.second, a.first) < atan2(b.second, b.first); });
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % 3 ? rnd(2, 25) : rnd(1, 5), type = rng() % 9;
        const long long Cs[] = {2, 5, 100, 1000000000};
        long long C = Cs[rng() % 4];
        long long sx = rnd(-C, C), sy = rnd(-C, C), th = rnd(0, 1);
        long long k = rng() % 2 ? 1 : rnd(1, 7000000), ox = rnd(-500000000, 500000000), oy = rnd(-500000000, 500000000);
        int from = rng() % on.size(), len = rnd(1, on.size());
        printf("%d\n", n);
        for (int i = 0; i < n; i++) {
            long long x = rnd(-C, C), y = rnd(-C, C);
            if (type == 1) x = sx, y = sy;                    // 全部同じ点
            if (type == 2) (th ? x : y) = sx;                 // 縦・横の一直線
            if (type == 3) y = th ? x : -x;                   // 斜めの一直線
            if (type == 4) x = rng() % 2 ? C : -C, y = rng() % 2 ? C : -C;   // 正方形の頂点だけ
            if (type == 5) {                                  // ほぼ円周上
                double t = rnd(0, 1000000) / 1000000.0 * 2 * acos(-1.0);
                x = llround(C * cos(t)), y = llround(C * sin(t));
            }
            if (type == 6 || type == 7) {                     // ちょうど円周上 (7 は連続する len 個の点から選ぶ)
                auto [a, b] = on[(from + rnd(0, (type == 6 ? on.size() : len) - 1)) % on.size()];
                if (type == 6 && rng() % 8 == 0) a = rnd(-40, 40), b = rnd(-40, 40);   // 内部の点
                x = ox + a * k, y = oy + b * k;
            }
            if (type == 8) y = sy + (rng() % 4 == 0) * (sy > 0 ? -1 : 1);   // ほぼ一直線
            printf("%lld %lld\n", x, y);
        }
    }
}
