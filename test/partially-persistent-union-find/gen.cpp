// 使い方: gen <seed>
// 出力: T / 各ケース「n q / 操作 q 行」。now = それまでの u の回数
// 操作: "u a b" 併合 (時刻が 1 進む) / "s t a b" 時刻 t で同じ成分か / "l t a" 時刻 t の a の成分の最小の頂点
//       "z t a" 時刻 t の a の成分のサイズ / "c a b" a と b が初めてつながった時刻
// t は 0 以上 now + 2 以下 (now を超えると now と同じ)
// u の選び方: 0 ランダム / 1 パス (i, i+1) / 2 スター (0, i) / 3 a = b ばかり
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int n, q;
        if (tc == 0) n = 1, q = 10;
        else if (tc < 4) n = 2, q = 15;
        else if (tc < 16) n = 1 + rng() % 8, q = 1 + rng() % 50;
        else n = 10 + rng() % 40, q = 50 + rng() % 150;
        int pat = rng() % 4;
        printf("%d %d\n", n, q);
        int now = 0, step = 0;
        auto rv = [&]() { return (int)(rng() % n); };
        for (int i = 0; i < q; i++) {
            int t = rng() % 10;
            int tq = rng() % (now + 3);
            if (t < 4) {
                int a = rv(), b = rv();
                if (pat == 1) a = step % n, b = (step + 1) % n;
                if (pat == 2) a = 0, b = step % n;
                if (pat == 3 && rng() % 3) b = a;
                if (pat == 1 || pat == 2) {
                    if (rng() % 2) swap(a, b);
                    step++;
                }
                printf("u %d %d\n", a, b);
                now++;
            } else if (t < 6) {
                printf("s %d %d %d\n", tq, rv(), rv());
            } else if (t == 6) {
                printf("l %d %d\n", tq, rv());
            } else if (t == 7) {
                printf("z %d %d\n", tq, rv());
            } else {
                printf("c %d %d\n", rv(), rv());
            }
        }
    }
}
