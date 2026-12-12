#include <bits/stdc++.h>
using namespace std;

// 入力: T、各ケースは n q mode、(mode = 1 で n > 0 なら) 01 文字列、q 個の「種類 a b」
int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long l, long long r) { return (long long)(rng() % (unsigned long long)(r - l + 1)) + l; };
    const vector<int> edge = {0, 1, 2, 63, 64, 65, 127, 128, 129, 4095, 4096, 4097};
    const vector<int> big = {262143, 262144, 262145, 300000};
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int n;
        if (t == 0) n = big[rnd(0, 3)];
        else if (t <= 12) n = edge[t - 1];
        else if (t <= 20) n = rnd(1, 10);
        else if (t <= 26) n = rnd(1, 300);
        else n = rnd(1, 20000);
        int q = rnd(1, 200), mode = rnd(0, 1);
        printf("%d %d %d\n", n, q, mode);
        // 詰まり具合: 空、ごく疎、半々、ほぼ全部、全部
        if (mode == 1 && n > 0) {
            int d = rnd(0, 4);
            string s(n, d >= 3 ? '1' : '0');
            if (d == 1 || d == 3) {
                int k = rnd(1, 5);
                while (k--) s[rnd(0, n - 1)] ^= 1;
            }
            if (d == 2) for (auto& c : s) c = '0' + rnd(0, 1);
            printf("%s\n", s.c_str());
        }
        // 64 の冪の境目、両端、直前に触った値の近く、範囲外を混ぜて選ぶ
        int last = 0;
        auto inside = [&]() -> int {
            int k = rnd(0, 5);
            long long x = rnd(0, n - 1);
            if (k == 0) x = rnd(0, 1) ? 0 : n - 1;
            if (k == 1) x = (x >> 6 << 6) - rnd(0, 1);
            if (k == 2) x = (x >> 12 << 12) - rnd(0, 1);
            if (k == 3) x = last + rnd(-1, 1);
            return last = clamp(x, 0LL, (long long)n - 1);
        };
        auto any = [&]() -> int {
            int k = rnd(0, 19);
            if (k == 0) return INT_MIN;
            if (k == 1) return INT_MAX;
            if (k == 2) return rnd(INT_MIN, INT_MAX);
            if (k <= 5 || n == 0) return rnd(0, 1) ? rnd(-70, 0) : n + rnd(-1, 70);
            return inside();
        };
        int ins = rnd(1, 4), era = rnd(1, 4);
        while (q--) {
            int c = rnd(0, 9 + ins + era), a, b = 0;
            if (c > 9) {
                c = c - 10 < ins ? 0 : 1;
                if (n == 0) c = 2;
            } else if (c <= 1) {
                c = 4 + c;
            } else if (c == 9 && rnd(0, 4)) {
                c = 8;
            }
            a = c <= 1 ? inside() : any();
            if (c >= 8) b = any();
            if (c >= 8 && a > b && rnd(0, 9)) swap(a, b);
            printf("%d %d %d\n", c, a, b);
        }
    }
}
