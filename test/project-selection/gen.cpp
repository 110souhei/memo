// 使い方: gen <seed>
// 出力: T / 各ケース「N M / 項 M 行」。項は先頭の種類で
//   0 c: 定数 / 1 i a b: x_i が 0 なら a、1 なら b / 2 i j a b c d: (x_i, x_j) = 00, 01, 10, 11 の費用 (劣モジュラ)
//   3 i j: x_i = 1 なら x_j = 1 / 4 i v: x_i = v に固定 / 5 i j k f0..f7: f[4 x_i + 2 x_j + x_k] (劣モジュラ)
//   6 i j c: x_i = 0 かつ x_j = 1 なら c (>= 0)
// 負の費用、i = j の 2 変数の項、制約を満たせない入力 (固定と含意の矛盾) を含む
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

mt19937_64 rng;
ll rnd(ll l, ll r) { return l + (ll)(rng() % (r - l + 1)); }

int main(int argc, char** argv) {
    rng.seed(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int N = tc % 6 == 0 ? rnd(1, 2) : rnd(1, 12);
        int M = tc % 10 == 1 ? 0 : rnd(0, 40);
        ll R = rng() % 4 == 0 ? 1000000000 : rnd(1, 10);
        int fixes = rng() % 3 == 0 ? 0 : rnd(0, 3);   // 固定の項はケースごとに少しだけ
        int imply = rnd(0, 4);                         // 含意の項の重み
        bool fewvar = rng() % 5 == 0;                   // 少ない変数に項を集める
        int V = fewvar ? min(N, 3) : N;
        printf("%d %d\n", N, M);
        for (int q = 0; q < M; q++) {
            int ty = rnd(0, 9 + imply);
            if (ty >= 10) ty = 3;
            if (ty == 3 || ty == 4) {
                if (ty == 4 && fixes == 0) ty = 1;
                else if (ty == 4) fixes--;
            }
            int i = rnd(0, V - 1), j = rnd(0, V - 1), k = rnd(0, V - 1);
            if (ty == 0) {
                printf("0 %lld\n", rnd(-R, R));
            } else if (ty == 1 || ty == 7) {
                printf("1 %d %lld %lld\n", i, rnd(-R, R), rnd(-R, R));
            } else if (ty == 2 || ty == 8) {
                ll a = rnd(-R, R), b = rnd(-R, R), c = rnd(-R, R), d = rnd(-R, R);
                if (b + c < a + d) {
                    ll def = a + d - b - c + (rng() % 2 ? 0 : rnd(0, R));
                    ll x = rnd(0, def);
                    b += x, c += def - x;
                }
                printf("2 %d %d %lld %lld %lld %lld\n", i, j, a, b, c, d);
            } else if (ty == 3) {
                printf("3 %d %d\n", i, j);
            } else if (ty == 4) {
                printf("4 %d %d\n", i, (int)(rng() % 2));
            } else if (ty == 5 || ty == 9) {
                if (N < 3) {
                    printf("0 0\n");
                    continue;
                }
                i = rnd(0, N - 1);
                do j = rnd(0, N - 1); while (j == i);
                do k = rnd(0, N - 1); while (k == i || k == j);
                ll f[8];
                int pat = rng() % 5;
                if (pat == 0) {
                    // 多重線形の形で係数を選ぶ: 2 次の係数は min(0, -a) 以下
                    ll c0 = rnd(-R, R), u[3], a = rnd(-R, R), p[3];
                    for (auto& x : u) x = rnd(-R, R);
                    for (auto& x : p) x = min(0LL, -a) - (rng() % 2 ? 0 : rnd(0, R));
                    for (int s = 0; s < 8; s++) {
                        int x1 = s >> 2 & 1, x2 = s >> 1 & 1, x3 = s & 1;
                        f[s] = c0 + u[0] * x1 + u[1] * x2 + u[2] * x3 + p[0] * x1 * x2 + p[1] * x1 * x3 + p[2] * x2 * x3 + a * x1 * x2 * x3;
                    }
                } else {
                    // 3 つとも 1 (0) なら利益、どれか 1 (0) なら費用 (3 次の係数が負のものと正のもの)
                    ll c = rnd(0, R);
                    for (int s = 0; s < 8; s++) {
                        if (pat == 1) f[s] = (s == 7 ? -c : 0);
                        else if (pat == 2) f[s] = (s == 0 ? -c : 0);
                        else if (pat == 3) f[s] = (s != 0 ? c : 0);
                        else f[s] = (s != 7 ? c : 0);
                    }
                }
                printf("5 %d %d %d", i, j, k);
                for (ll x : f) printf(" %lld", x);
                printf("\n");
            } else {
                printf("6 %d %d %lld\n", i, j, rnd(0, R));
            }
        }
    }
}
