// 使い方: gen <seed>
// 出力: T / 各ケース「n m s t L / from to cap cost (m 行)」
// 半分は一般のグラフ (コスト 0 以上、自己ループ・多重辺あり)、半分は DAG (u < v、負のコストあり)
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 20;
    printf("%d\n", T);
    while (T--) {
        int n = 2 + rng() % 4, m = rng() % 7;
        bool dag = rng() % 2;
        int s = rng() % n, t = rng() % (n - 1);
        if (t >= s) t++;
        printf("%d %d %d %d %d\n", n, m, s, t, (int)(rng() % 12));
        for (int i = 0; i < m; i++) {
            int u = rng() % n, v = rng() % n, cap = rng() % 4;
            int cost = dag ? (int)(rng() % 11) - 5 : (int)(rng() % 6);
            if (dag) {
                if (u == v) v = (u + 1) % n;
                if (u > v) swap(u, v);
            }
            printf("%d %d %d %d\n", u, v, cap, cost);
        }
    }
}
