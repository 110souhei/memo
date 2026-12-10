// argument-sort のテスト入力を作る。使い方: gen <seed>
// 出力: N と N 個の点 (x, y)。|x|, |y| <= 2^31 - 1 (ライブラリが保証する範囲)
// naive が誤差なく比べられるよう、原点から見た向き (約分した方向ベクトル) の成分は 1000 以下にする
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char** argv) {
    unsigned long long seed = argc > 1 ? stoull(argv[1]) : 0;
    mt19937_64 rng(seed);
    auto rnd = [&](ll lo, ll hi) { return uniform_int_distribution<ll>(lo, hi)(rng); };
    const ll M = (1LL << 31) - 1;

    int n = rnd(0, 9) == 0 ? (int)rnd(1, 2000) : (int)rnd(1, 60);
    int mode = (int)rnd(0, 2);
    vector<pair<ll, ll>> ps;
    if (mode == 0) {
        // 座標範囲が小さい: 同じ偏角の点・原点・軸上の点がたくさん出る
        ll R = vector<ll>{1, 2, 3, 5}[rnd(0, 3)];
        for (int i = 0; i < n; i++) ps.push_back({rnd(-R, R), rnd(-R, R)});
    } else if (mode == 1) {
        ll R = vector<ll>{10, 100, 1000}[rnd(0, 2)];
        for (int i = 0; i < n; i++) ps.push_back({rnd(-R, R), rnd(-R, R)});
    } else {
        // 座標が大きい: 小さい方向ベクトル (dx, dy) を k 倍する。k を最大にすると座標が 2^31 - 1 に届く
        ll D = rnd(0, 1) ? 2 : 100;
        for (int i = 0; i < n; i++) {
            ll dx = rnd(-D, D), dy = rnd(-D, D);
            ll m = max(llabs(dx), llabs(dy));
            if (m == 0) {
                ps.push_back({0, 0});
                continue;
            }
            ll kmax = M / m;
            ll k = rnd(0, 2) == 0 ? kmax : rnd(1, kmax);
            ps.push_back({dx * k, dy * k});
        }
    }
    cout << n << '\n';
    for (auto [x, y] : ps) cout << x << ' ' << y << '\n';
}
