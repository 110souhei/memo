// 使い方: gen <seed>
// 出力: N / A。同じ値が並ぶケースを多くする
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = rng() % 41;
    long long v = rng() % 2 ? 3 : 1000000000;
    printf("%d\n", n);
    for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % (2 * v + 1)) - v);
    printf("\n");
}
