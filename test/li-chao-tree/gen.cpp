// 使い方: gen <seed>
// 出力: k / xs (k 個) / q / クエリ (q 行)
//   0 a b       : 直線 y = ax + b を足す
//   1 a b l r   : x in [l, r) だけに足す
//   2 x         : x (xs のどれか) での最小値
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % (rng() % 2 ? 6 : 60);
    long long R = rng() % 2 ? 10 : 1000000;
    vector<long long> xs(k);
    for (auto& x : xs) x = (long long)(rng() % (2 * R + 1)) - R;
    printf("%d\n", k);
    for (auto x : xs) printf("%lld ", x);
    printf("\n");
    int q = 200;
    printf("%d\n", q);
    long long A = rng() % 2 ? 5 : 1000000;
    for (int i = 0; i < q; i++) {
        int t = rng() % 3;
        long long a = (long long)(rng() % (2 * A + 1)) - A, b = (long long)(rng() % (2 * A * R + 1)) - A * R;
        if (t == 0) printf("0 %lld %lld\n", a, b);
        else if (t == 1) {
            long long l = (long long)(rng() % (2 * R + 3)) - R - 1, r = (long long)(rng() % (2 * R + 3)) - R - 1;
            if (l > r) swap(l, r);
            printf("1 %lld %lld %lld %lld\n", a, b, l, r);
        } else printf("2 %lld\n", xs[rng() % k]);
    }
}
