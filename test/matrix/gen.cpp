// 使い方: gen <seed>
// 出力: T / 各ケース「h m w e / A (h x m) / B (m x w) / C (h x m) / D (m x m) / v (長さ m)」
// A*B, A+C, A-C, D^e, A*v を計算させる。値は unsigned long long (2^64 で割った余り) で扱う
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int t = 20;
    printf("%d\n", t);
    while (t--) {
        int h = 1 + rng() % 5, m = 1 + rng() % 5, w = 1 + rng() % 5, e = rng() % 61;
        bool small = rng() % 2;
        auto val = [&]() { return small ? rng() % 4 : rng(); };
        printf("%d %d %d %d\n", h, m, w, e);
        auto mat = [&](int r, int c) {
            for (int i = 0; i < r; i++) {
                for (int j = 0; j < c; j++) printf("%llu ", (unsigned long long)val());
                printf("\n");
            }
        };
        mat(h, m), mat(m, w), mat(h, m), mat(m, m), mat(1, m);
    }
}
