// 使い方: gen <seed>
// 出力: T / 各ケース「k / r_1 m_1 / ... / r_k m_k」
// 小さい法だけのケースと、大きい法 1 つ + 小さい法のケースを混ぜる (愚直解が全探索できる範囲)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (hi - lo + 1)); };
    int t = 30;
    printf("%d\n", t);
    while (t--) {
        int k = rnd(0, 4);
        bool big = rng() % 3 == 0;
        printf("%d\n", k);
        for (int i = 0; i < k; i++) {
            long long m = (big && i == 0) ? rnd(1, 1000000000) : rnd(1, 12);
            long long r = rnd(-3 * m, 3 * m);  // 負の値や法以上の値もそのまま渡す
            printf("%lld %lld\n", r, m);
        }
    }
}
