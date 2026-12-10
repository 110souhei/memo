// 使い方: gen <seed>
// 出力: T / 各ケース「s」 (英小文字、文字の種類は少なめ)。空文字列のケースは "-" で表す
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 50;
    printf("%d\n", T);
    while (T--) {
        int n = rng() % (rng() % 2 ? 10 : 300), k = 1 + rng() % 3;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % k);
        puts(s.empty() ? "-" : s.c_str());
    }
}
