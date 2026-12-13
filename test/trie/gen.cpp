// 使い方: gen <seed> [big]
// 出力: T / 各ケースの前に空行 / "q" / 操作 q 行。文字列は 'a'..'z' からなる長さ 1 以上
//   "0 s": s を 1 個追加 / "1 s": s を 1 個削除 / "2 s": s の個数 / "3 p": p を接頭辞に持つ文字列の個数
//   "4 k": 辞書順で k 番目 (0-indexed、重複も数える。k < 全体の個数のときだけ出す) / "5": 全体の個数
// 答え: 操作 1 ごとに消せたら 1、なければ 0。操作 2 / 3 / 5 ごとに個数、操作 4 ごとにその文字列を 1 行ずつ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    int T = big ? 1 : 30;
    printf("%d\n", T);
    while (T--) {
        int q = big ? 200000 : 1 + rng() % 30;
        int sigma = big ? 26 : 1 + rng() % 3, maxlen = big ? 20 : 3;
        auto rs = [&]() {
            int len = 1 + rng() % maxlen;
            string s;
            for (int i = 0; i < len; i++) s += char('a' + rng() % sigma);
            return s;
        };
        long long total = 0;
        printf("\n%d\n", q);
        for (int i = 0; i < q; i++) {
            int t = big ? (rng() % 2 == 0 ? 0 : 1 + rng() % 5) : rng() % 6;
            if (t == 4 && total == 0) t = 0;
            if (t == 0) {
                printf("0 %s\n", rs().c_str());
                total++;
            } else if (t == 4) {
                printf("4 %lld\n", (long long)(rng() % total));
            } else if (t == 5) {
                printf("5\n");
            } else {
                printf("%d %s\n", t, rs().c_str());
            }
            // 操作 1 で消えたかは gen では分からないので、total は多めに見積もらないよう sol と同じく数え直さない。
            // そのため 4 の k は「追加した数 - 削除の試行数」を下回るように調整する
            if (t == 1 && total > 0) total--;
        }
    }
}
