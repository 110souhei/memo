// 使い方: gen <seed>
// 出力: T / 各ケース「text pattern」 (pattern は空でない。text が空なら "-")
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 50;
    printf("%d\n", T);
    while (T--) {
        int k = 1 + rng() % 3;
        auto rs = [&](int n) { string s; for (int i = 0; i < n; i++) s += char('a' + rng() % k); return s; };
        string t = rs(rng() % 60), p = rs(1 + rng() % 5);
        printf("%s %s\n", t.empty() ? "-" : t.c_str(), p.c_str());
    }
}
