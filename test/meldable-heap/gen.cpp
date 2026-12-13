// 使い方: gen <seed> [big]
// 出力: T / 各ケースの前に空行 / "K q" / 操作 q 行。ヒープは 0..K-1
//   "0 h x": ヒープ h に x を追加 / "1 h": ヒープ h の最小値を取り除く (空のときは出さない)
//   "2 a b": ヒープ b を a に併合し b は空になる (a != b) / "3 h x": ヒープ h の全要素に x を足す / "4 h": 要素数
// 答え: 操作 1 ごとに取り除いた最小値、操作 4 ごとに要素数を 1 行ずつ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    auto rnd = [&](long long lo, long long hi) { return lo + (long long)(rng() % (unsigned long long)(hi - lo + 1)); };
    int T = big ? 1 : 30;
    printf("%d\n", T);
    while (T--) {
        int K = big ? 1000 : rnd(1, 4), q = big ? 500000 : rnd(1, 25);
        long long V = big ? 1000000000 : 10;
        vector<long long> cnt(K);
        printf("\n%d %d\n", K, q);
        for (int i = 0; i < q; i++) {
            int t = rnd(0, 4), h = rnd(0, K - 1);
            if (t == 1 && cnt[h] == 0) t = 0;
            if (t == 2 && K == 1) t = 0;
            if (t == 0) {
                printf("0 %d %lld\n", h, rnd(-V, V));
                cnt[h]++;
            } else if (t == 1) {
                printf("1 %d\n", h);
                cnt[h]--;
            } else if (t == 2) {
                int b = rnd(0, K - 2);
                if (b >= h) b++;
                printf("2 %d %d\n", h, b);
                cnt[h] += cnt[b];
                cnt[b] = 0;
            } else if (t == 3) {
                printf("3 %d %lld\n", h, rnd(-V / 2, V / 2));
            } else {
                printf("4 %d\n", h);
            }
        }
    }
}
