// 使い方: gen <seed>
// 出力: T / 各ケース「N M / a_1 .. a_N / b_1 .. b_M」。値は -50 から 50
// N = M = 0、N = 1、N ≠ M、同じ値ばかり、0 と 1 だけ、などを混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n, m;
        if (t == 0) n = m = 0;
        else if (t == 1) n = m = 1;
        else if (t == 2) n = rng() % 5, m = rng() % 5;
        else if (t % 3 == 0) n = m = rng() % 81;
        else n = rng() % 81, m = rng() % 81;
        int kind = rng() % 4;  // 0: ランダム 1: 同じ値 2: 0 と 1 3: 小さい値
        int same = (int)(rng() % 101) - 50;
        printf("%d %d\n", n, m);
        for (int len : {n, m}) {
            for (int i = 0; i < len; i++) {
                int x;
                if (kind == 0) x = (int)(rng() % 101) - 50;
                else if (kind == 1) x = same;
                else if (kind == 2) x = rng() % 2;
                else x = (int)(rng() % 5) - 2;
                printf("%d ", x);
            }
            printf("\n");
        }
    }
}
