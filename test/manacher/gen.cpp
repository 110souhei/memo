// 使い方: gen <seed>
// 出力: 文字列 1 行 (空文字列のときは "-")。回文が多く出るよう、文字の種類は 1〜3 にする
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = rng() % 41;
    int k = 1 + rng() % 3;
    string s;
    for (int i = 0; i < n; i++) s += char('a' + rng() % k);
    puts(s.empty() ? "-" : s.c_str());
}
