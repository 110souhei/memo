// 使い方: gen <seed>
// 出力: T / 各行 n (0 から 3000、ときどき平方数の前後と 10^18 付近)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 50;
    printf("%d\n", T);
    while (T--) {
        long long n;
        int t = rng() % 4;
        if (t == 0) { long long s = rng() % 55; n = s * s + (long long)(rng() % 3) - 1; if (n < 0) n = 0; }
        else if (t == 1) { long long s = 1000000000 - rng() % 3; n = s * s + (long long)(rng() % 3) - 1; }   // isqrt だけ確かめる
        else if (t == 2 && rng() % 4 == 0) n = LLONG_MAX - (long long)(rng() % 3);   // isqrt の上端
        else n = rng() % 3001;
        printf("%lld\n", n);
    }
}
