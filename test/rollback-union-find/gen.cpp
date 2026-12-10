// 使い方: gen <seed>
// 出力: T / 各ケース「n q / 操作 q 行」
// 操作: "u a b" 併合 / "z" 直前の併合を取り消す / "s" 時点を保存 / "r" 最後に保存した時点に戻す / "q a b" 問い合わせ
// z は取り消せる併合があるとき、r は保存した時点があるときだけ出す (時点の保存は戻すと捨てる)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int n = 1 + rng() % 8, q = 1 + rng() % 40;
        printf("%d %d\n", n, q);
        int ops = 0;
        vector<int> snaps;
        for (int i = 0; i < q; i++) {
            int t = rng() % 10;
            if (t < 4) {
                printf("u %d %d\n", (int)(rng() % n), (int)(rng() % n));
                ops++;
            } else if (t == 4 && ops > (snaps.empty() ? 0 : snaps.back())) {
                printf("z\n");
                ops--;
            } else if (t == 5) {
                printf("s\n");
                snaps.push_back(ops);
            } else if (t == 6 && !snaps.empty()) {
                printf("r\n");
                ops = snaps.back();
                snaps.pop_back();
            } else {
                printf("q %d %d\n", (int)(rng() % n), (int)(rng() % n));
            }
        }
    }
}
