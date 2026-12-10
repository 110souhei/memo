// 使い方: gen <seed>
// 出力: q / クエリ (q 行) 「t a b」。値は 2^30 未満
//   0 x: 追加, 1 x: (あれば) 1 個削除, 2 x: 個数, 3 x: min xor, 4 x: max xor,
//   5 k mask: (y xor mask) の k 番目, 6 x mask: (y xor mask) < x の個数
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    long long V = rng() % 2 ? 16 : (1LL << 30);
    int q = 300;
    printf("%d\n", q);
    for (int i = 0; i < q; i++) {
        int t = rng() % 7;
        if (i < 5) t = 0;
        long long a = rng() % V, b = rng() % V;
        if (t == 5) a = rng() % 40;
        printf("%d %lld %lld\n", t, a, b);
    }
}
