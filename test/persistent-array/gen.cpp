// 使い方: gen <seed> [big]
// 出力: T / 各ケースの「初期配列 + 操作列」
//   - 1 行目: T (20〜50)。big を指定すると 1。
//   - 各ケースは空行で区切る。
//   - 空行のあとに: n q
//   - n は配列長 (1〜8 通常、2×10^5 big)。
//   - q はクエリ数 (1〜10 通常、2×10^5 big)。
//   - 次行: n 個の整数 (0〜10 通常、10^9 big)。
//   - 次の q 行: 操作
//        1 v i x  : 版 v の配列をコピーし、位置 i を x に書き換えた新しい版を作る。
//        2 v i    : 版 v の位置 i の値を出力。
//   - ここで v は既に作成済みの版番号 (0 以降)。新版は自動で次の番号（roots.size()）となる。
//   - インデックスは 0 から始まる。
//
// 答え: sol.cpp と naive.cpp は各ケースの 2 行目（get クエリ）に対して、その値を 1 行ずつ出力する。
//       それ以外は何も出力しない。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        const int n = 200000;
        const int q = 200000;
        printf("1\n\n%d %d\n", n, q);
        for (int i = 0; i < n; ++i) {
            printf("%lld%s", 1000000000LL, i + 1 == n ? "\n" : " ");
        }
        int ver = 1; // root 0 exists already
        for (int op = 0; op < q; ++op) {
            if (op % 2 == 0) {  // set
                int v = rng() % ver;
                int idx = rng() % n;
                long long x = (rng() % 1000000000LL) + 1;
                printf("1 %d %d %lld\n", v, idx, x);
                ++ver;
            } else {            // get
                int v = rng() % ver;
                int idx = rng() % n;
                printf("2 %d %d\n", v, idx);
            }
        }
        return 0;
    }

    int T = 20 + rng() % 31; // 20~50
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8; // 1..8
        int q = 1 + rng() % 10; // 1..10
        printf("\n%d %d\n", n, q);
        for (int i = 0; i < n; ++i) {
            printf("%lld%s", (long long)(rng() % 11), i + 1 == n ? "\n" : " ");
        }
        vector<int> vers(1, 0); // version 0 exists
        for (int i = 0; i < q; ++i) {
            int type = rng() % 2; // 0 set, 1 get
            if (type == 0) { // set
                int v = rng() % (int)vers.size();
                int idx = rng() % n;
                long long x = (long long)(rng() % 11);
                printf("1 %d %d %lld\n", v, idx, x);
                vers.push_back(vers.size()); // new version id
            } else { // get
                int v = rng() % (int)vers.size();
                int idx = rng() % n;
                printf("2 %d %d\n", v, idx);
            }
        }
    }
    return 0;
}
