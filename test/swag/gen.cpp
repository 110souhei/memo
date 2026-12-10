// 使い方: gen <seed>
// 出力: T / 各ケース「q / 操作 q 行」。"p a b" 一次関数 a x + b を後ろに入れる / "o" 先頭を出す / "f x" 先頭から順に合成して x に適用 / "t" 先頭と個数
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 15;
    printf("%d\n", T);
    while (T--) {
        int q = 1 + rng() % 60, sz = 0;
        printf("%d\n", q);
        for (int i = 0; i < q; i++) {
            int t = rng() % 4;
            if (t == 0 || (sz == 0 && t != 2)) printf("p %d %d\n", (int)(rng() % 10), (int)(rng() % 10)), sz++;
            else if (t == 1) printf("o\n"), sz--;
            else if (t == 2) printf("f %d\n", (int)(rng() % 10));
            else printf("t\n");
        }
    }
}
