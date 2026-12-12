// 使い方: gen <seed>
// 出力: T / 各ケース「n q / 操作 q 行」。版 0 が初期状態で、u のたびに次の番号の版ができる
// 操作: "u k a b" 版 k に辺を足す / "s k a b" 版 k で同じ成分か / "l k a" 版 k の a の成分の最小の頂点
//       "z k a" 版 k の a の成分のサイズ
// k の選び方: 最新の版 / ランダム / 版 0 / 最近の版。n は永続配列の段の境目 (8, 9, 64, 65, 512 超) も出す
// u の選び方: 0 ランダム / 1 パス (i, i+1) / 2 スター (0, i) / 3 a = b ばかり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    const int special[] = {8, 9, 64, 65, 513, 600};
    for (int tc = 0; tc < T; tc++) {
        int n, q;
        if (tc == 0) n = 1, q = 10;
        else if (tc < 3) n = 2, q = 15;
        else if (tc < 14) n = 1 + rng() % 8, q = 1 + rng() % 50;
        else if (tc < 17) n = 10 + rng() % 70, q = 50 + rng() % 150;
        else n = special[rng() % 6], q = 200 + rng() % 200;
        int pat = rng() % 4;
        printf("%d %d\n", n, q);
        int vers = 1, step = 0;
        auto rv = [&]() { return (int)(rng() % n); };
        auto rk = [&]() {
            int m = rng() % 4;
            if (m == 0) return vers - 1;
            if (m == 1) return (int)(rng() % vers);
            if (m == 2) return 0;
            return max(0, vers - 1 - (int)(rng() % 4));
        };
        for (int i = 0; i < q; i++) {
            int t = rng() % 10;
            int k = rk();
            if (t < 5) {
                int a = rv(), b = rv();
                if (pat == 1) a = step % n, b = (step + 1) % n;
                if (pat == 2) a = 0, b = step % n;
                if (pat == 3 && rng() % 3) b = a;
                if (pat == 1 || pat == 2) {
                    if (rng() % 2) swap(a, b);
                    step++;
                }
                printf("u %d %d %d\n", k, a, b);
                vers++;
            } else if (t < 7) {
                printf("s %d %d %d\n", k, rv(), rv());
            } else if (t < 9) {
                printf("z %d %d\n", k, rv());
            } else {
                printf("l %d %d\n", k, rv());
            }
        }
    }
}
