// 使い方: gen <seed> [big]
// 出力:
//   T
//   <blank line>
//   n q
//   f[0] f[1] ... f[n-1]
//   op1_type op1_params
//   op2_type op2_params
//   ...
// 答え:
//   For each query output the corresponding value on its own line
//   0: dist(v)
//   1: cycle_len(v)
//   2: same_cycle(u, v)  -> 1 if true, 0 otherwise
//   3: jump(v, k)        -> the node after applying f k times
//
//   The outputs of all queries are printed in the order of the queries,
//   one per line, without any separating blank lines.
//
//   For query type 2, if u==v the answer is 1 (same cycle).
//
//   For jump, k can be 0, which returns v itself.
//
//   All values are 0-indexed.
//
//   Example of a small case:
//
//   1
//
//   3 4
//   1 0 2
//   0 2
//   1 0
//   2 1 2
//   3 0 5
//
//   Output for this case would be:
//
//   1
//   1
//   1
//   2
//
//   (dist(2)=1, cycle_len(0)=1, same_cycle(1,2)=1, jump(0,5)=2)*
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const bool isBig = (argc > 2 && string(argv[2]) == "big");

    if (isBig) {
        const int T = 1;
        const int n = 200000;
        const int q = 200000;
        printf("%d\n", T);

        printf("\n");
        printf("%d %d\n", n, q);
        // generate f
        for (int i = 0; i < n; ++i) {
            printf("%d%s", int(rng() % n), (i + 1 == n ? "\n" : " "));
        }
        // generate q queries
        for (int i = 0; i < q; ++i) {
            int type = int(rng() % 4); // 0..3
            if (type == 0) {
                int v = int(rng() % n);
                printf("0 %d\n", v);
            } else if (type == 1) {
                int v = int(rng() % n);
                printf("1 %d\n", v);
            } else if (type == 2) {
                int u = int(rng() % n);
                int v = int(rng() % n);
                printf("2 %d %d\n", u, v);
            } else { // type 3
                int v = int(rng() % n);
                long long k = rng() % (1000000000000000000ULL + 1);
                printf("3 %d %lld\n", v, k);
            }
        }
        return 0;
    }

    int T = 40; // fixed: non‑const so it can be decremented
    printf("%d\n", T);
    while (T--) {
        int n = 1 + int(rng() % 8);          // 1..8
        int q = 1 + int(rng() % 12);         // 1..12

        printf("\n");
        printf("%d %d\n", n, q);

        // generate functional graph f
        vector<int> f(n);
        for (int i = 0; i < n; ++i) {
            f[i] = int(rng() % n);
        }
        for (int i = 0; i < n; ++i) {
            printf("%d%s", f[i], (i + 1 == n ? "\n" : " "));
        }

        // generate queries
        for (int i = 0; i < q; ++i) {
            int type = int(rng() % 4); // 0..3
            if (type == 0) {
                int v = int(rng() % n);
                printf("0 %d\n", v);
            } else if (type == 1) {
                int v = int(rng() % n);
                printf("1 %d\n", v);
            } else if (type == 2) {
                int u = int(rng() % n);
                int v = int(rng() % n);
                printf("2 %d %d\n", u, v);
            } else { // type 3
                int v = int(rng() % n);
                long long k = int(rng() % 11); // small k for brute force
                printf("3 %d %lld\n", v, k);
            }
        }
    }
    return 0;
}
