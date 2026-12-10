// 使い方: gen <seed>
// 出力: q / 「t x」(q 行)。0: 追加, 1: 作れるか, 2: max_xor, 3: min_xor, 4: k 番目 (x を k とする)
// 愚直解が作れる値を全部持つので、追加は 10 回まで
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    unsigned long long V = rng() % 2 ? 64 : (1ULL << 60);
    int q = 80, ins = 0;
    printf("%d\n", q);
    for (int i = 0; i < q; i++) {
        int t = rng() % 5;
        if (t == 0 && ins >= 10) t = 1;
        if (t == 0) ins++;
        unsigned long long x = rng() % V;
        if (t == 4) x = rng() % 1100;
        printf("%d %llu\n", t, x);
    }
}
