// 使い方: gen <seed>
// 出力: T / 各ケース「k / p_1 ... p_k (パターン) / t」(文字は a から c、t が空なら "-")
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int a = 1 + rng() % 3, k = 1 + rng() % 6;
        auto rs = [&](int n) { string s; for (int i = 0; i < n; i++) s += char('a' + rng() % a); return s; };
        printf("%d\n", k);
        for (int i = 0; i < k; i++) printf("%s ", rs(1 + rng() % 4).c_str());
        string t = rs(rng() % 50);
        printf("\n%s\n", t.empty() ? "-" : t.c_str());
    }
}
