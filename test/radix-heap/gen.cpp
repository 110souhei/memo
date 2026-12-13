// 使い方: gen <seed> [big]
// 出力: T / 各ケースの前に空行 / "q" / 操作 q 行
//   "0 x": キー x を追加 (x は直前に取り出したキー以上。まだ取り出していなければ 0 以上)
//   "1": キー最小の要素を取り出す (空のときは出さない) / "2": 要素数
// 答え: 操作 1 ごとに取り出したキー (同じキーが複数あるときはどれを取り出してもキーは同じ)、操作 2 ごとに要素数を 1 行ずつ
#include <bits/stdc++.h>
using namespace std;
using ull = unsigned long long;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";
    int T = big ? 1 : 30;
    printf("%d\n", T);
    while (T--) {
        int q = big ? 1000000 : 1 + rng() % 25;
        // 小さいケースは差を 0..10 にして同じキーを多くする。ときどき大きい差でビットの高いバケットを使う
        ull D = big ? 1000000000000ULL : (rng() % 4 == 0 ? (1ULL << 58) : 10);   // 2^58 × 25 回でも桁あふれしない
        multiset<ull> s;
        ull last = 0;
        printf("\n%d\n", q);
        for (int i = 0; i < q; i++) {
            int t = big ? (rng() % 2 == 0 ? 0 : 1) : rng() % 5;
            if (t != 2 && t != 0 && s.empty()) t = 0;
            if (t >= 3) t = 0;
            if (t == 0) {
                ull x = last + rng() % (D + 1);
                printf("0 %llu\n", x);
                s.insert(x);
            } else if (t == 1) {
                printf("1\n");
                last = *s.begin();
                s.erase(s.begin());
            } else {
                printf("2\n");
            }
        }
    }
}
