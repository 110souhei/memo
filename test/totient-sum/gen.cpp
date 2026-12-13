// 使い方: gen <seed> [big]
// 出力:
//   T
//   (for each case)
//     <空行>
//     N   // N: 0〜10000 の整数 (small) もしくは 10000000000 (big)
// 答え: 各ケースに対して totient_sum(N) を計算した結果
//   (mod 998244353) を1行ずつ出力する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));

    bool bigMode = (argc > 2 && string(argv[2]) == "big");
    int T = bigMode ? 1 : (20 + rng() % 31);   // 20〜50
    printf("%d\n", T);

    // 0〜10000 以内の素数リスト作成 (small case 用)
    vector<int> primes;
    vector<bool> isComp(10001, false);
    for (int i = 2; i <= 10000; ++i) {
        if (!isComp[i]) {
            primes.push_back(i);
            for (long long j = 1LL * i * i; j <= 10000; j += i) isComp[j] = true;
        }
    }

    for (int caseIdx = 0; caseIdx < T; ++caseIdx) {
        printf("\n");                      // 空行
        long long N;
        if (bigMode) {
            N = 10000000000LL;
        } else {
            int choice = rng() % 100;      // 0〜99
            if (choice < 2) {              // 0 or 1
                N = rng() % 2;
            } else if (choice < 10) {      // 素数
                N = primes[rng() % primes.size()];
            } else {                       // 1〜10000
                N = rng() % 10000 + 1;
            }
        }
        printf("%lld\n", N);
    }

    return 0;
}
