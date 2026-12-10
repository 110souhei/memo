// 使い方: gen <seed>
// 出力: T / 各行「x y m」(m は 1 から 300、半分ほどは y = x^k となるように選ぶ)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 300;
    printf("%d\n", T);
    while (T--) {
        long long m;
        int t = rng() % 3;
        if (t == 0) m = 1 + rng() % 300;
        else if (t == 1) m = 1LL << (rng() % 9);   // 2 の冪
        else m = 1 + rng() % 30;
        long long x = rng() % m, y = rng() % m;
        if (rng() % 2) {
            y = 1 % m;
            for (int k = rng() % 40; k--;) y = y * x % m;
        }
        printf("%lld %lld %lld\n", x, y, m);
    }
}
