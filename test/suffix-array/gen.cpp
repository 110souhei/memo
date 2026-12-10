// 使い方: gen <seed>
// 出力: T / 各ケース「s」 (空文字列は "-")
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 10;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % (rng() % 2 ? 8 : 200), k = 1 + rng() % 4;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % k);
        puts(s.empty() ? "-" : s.c_str());
    }
}
