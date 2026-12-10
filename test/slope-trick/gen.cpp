// 使い方: gen <seed>
// 出力: q / 「t a b」(q 行)
//   0 a: f += a, 1 a: f += max(0, x - a), 2 a: f += max(0, a - x), 3 a: f += |x - a|,
//   4: 累積 min (左から), 5: 累積 min (右から), 6 a b: スライド最小 (a <= b), 7 a: f(a) を出す, 8: min f を出す
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int q = 60;
    printf("%d\n", q);
    for (int i = 0; i < q; i++) {
        int t = rng() % 9;
        int a = (int)(rng() % 41) - 20, b = (int)(rng() % 7) - 3;
        if (t == 6) {
            a = (int)(rng() % 7) - 3;
            if (a > b) swap(a, b);
        }
        printf("%d %d %d\n", t, a, b);
    }
}
