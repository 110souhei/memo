// 使い方: gen <seed>
// 出力: T / 各行に文字列 (a から c、長さ 1 から 40)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 40, a = 1 + rng() % 3;
        string s;
        for (int i = 0; i < n; i++) s += char('a' + rng() % a);
        printf("%s\n", s.c_str());
    }
}
