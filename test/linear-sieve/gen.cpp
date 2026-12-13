// 使い方: gen <seed> [big]
// 出力: 第1行にテストケース数T（小さいケース）は20〜50の乱数、
//       その後T個のケースを空行で区切って出力する。  
// 各ケースのフォーマットは以下のとおり。  
// ──────────────────────────────────────
// n            (1 ≤ n ≤ 8) – 線形素数判定の上限  
// q            (1 ≤ q ≤ n) – そのケースで問い合わせる整数の個数  
// a1 a2 ... aq (1 ≤ ai ≤ n) – 質問として与える整数  
// ──────────────────────────────────────  
// bigモード（引数に "big" が付く）では  
// T = 1、空行なしで n = 10^7 を出力し、速度確認専用ケースにする。  
//  
// 答え: 各ケースに対し、各質問 a_i ごとに1行出力する。  
//   行の内容は  
//     k p1 e1 p2 e2 … pk ek  
//   ここで k は a_i の素因数の個数、p_j は昇順の素数、e_j はその指数。  
//   例えば a_i = 12 (=2^2*3) の場合は  
//     2 2 2 3 1  
//   と出力する。  
// すべてのケースで出力の順序は質問が与えられた順に従う。  

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const long long BIG_N = 10000000LL;

    if (argc > 2 && string(argv[2]) == "big") {
        // 大きいケース：速度確認専用
        printf("1\n");
        printf("%lld\n", BIG_N);
        return 0;
    }

    // 小さいケース
    int T = int(rng() % 31 + 20);   // 20〜50
    printf("%d\n", T);
    while (T--) {
        printf("\n");   // 先頭に空行を挿入

        int n = int(rng() % 8 + 1);          // 1〜8
        int q = int(rng() % n + 1);          // 1〜n
        printf("%d\n", n);
        printf("%d\n", q);
        for (int i = 0; i < q; ++i) {
            int x = int(rng() % n + 1);      // 1〜n
            printf("%d%s", x, i + 1 == q ? "\n" : " ");
        }
    }
    return 0;
}
