// 使い方: gen <seed>
// 出力: T / 各ケース「mode n q / 初期値 n 個 / 操作 q 行」
// mode: 0 = int の less、1 = int の greater、2 = 長い string、3 = 組を 1 つ目だけで比べる
// 操作: "0 x" x を追加 / "1" 最小を取り出す / "2" 最大を取り出す (空のときは出さない)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    while (T--) {
        int kind = rng() % 4;
        int n = kind == 0 ? rng() % 3 : kind == 3 ? rng() % 200 : rng() % 12;
        int q = kind == 3 ? 1 + rng() % 300 : 1 + rng() % 40;
        // 値の範囲。1 のときはすべて同じ値
        long long range = vector<long long>{1, 3, 20, 2000000001}[rng() % 4];
        auto value = [&]() { return (long long)(rng() % range) - (range > 20 ? 1000000000 : range / 2); };
        vector<long long> a(n);
        for (auto& x : a) x = value();
        int order = rng() % 4;
        if (order == 0) sort(a.begin(), a.end());
        if (order == 1) sort(a.rbegin(), a.rend());
        printf("%d %d %d\n", (int)(rng() % 4), n, q);
        for (auto x : a) printf("%lld ", x);
        printf("\n");
        // 追加の割合と、取り出すときに最小を選ぶ割合 (%)。ときどき切り替える。追加が 0% の間に空になりやすい
        int add = 50, low = 50;
        for (int i = 0, sz = n; i < q; i++) {
            if (i % 15 == 0) {
                add = vector<int>{0, 20, 50, 80, 100}[rng() % 5];
                low = vector<int>{0, 50, 50, 100}[rng() % 4];
            }
            if (sz == 0 || (int)(rng() % 100) < add) {
                printf("0 %lld\n", value());
                sz++;
            } else {
                printf("%d\n", (int)(rng() % 100) < low ? 1 : 2);
                sz--;
            }
        }
    }
}
