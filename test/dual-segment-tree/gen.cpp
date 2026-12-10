// 使い方: gen <seed>
// 出力: n q / a (n 個) / クエリ (q 行): 「0 l r b c」で [l, r) の各 x を b x + c に、「1 k」で a[k] を出す (mod 998244353)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int n = 1 + rng() % (rng() % 2 ? 9 : 200), q = 300;
    long long V = rng() % 2 ? 3 : 998244353;
    printf("%d %d\n", n, q);
    for (int i = 0; i < n; i++) printf("%lld ", (long long)(rng() % V));
    printf("\n");
    for (int i = 0; i < q; i++) {
        if (rng() % 2) {
            int l = rng() % (n + 1), r = rng() % (n + 1);
            if (l > r) swap(l, r);
            printf("0 %d %d %lld %lld\n", l, r, (long long)(rng() % V), (long long)(rng() % V));
        } else {
            printf("1 %d\n", (int)(rng() % n));
        }
    }
}
