// 使い方: gen <seed> [big]
// 出力: 最初に整数 T (通常 20〜50, big のときは 1) を出力し、
//       そのあとで T 個のテストケースが続く。各テストケースの前には必ず空行が入る。  
//       テストケースは 1 行で構成される整数 n と q を含む。n は 0〜7、q は 0〜30。  
//       その後に q 行、各行は t i k (t=1,2,3)。t=3 の場合 k は 0。  
//       big モードでは n = 5000, q = 100000。  
// 答え: 各クエリに対し、整数 0〜998244352 を出力する。  
//       t=1 は unsigned Stirling number of the first kind c(i,k),  
//       t=2 は Stirling number of the second kind S(i,k),  
//       t=3 は Bell number B(i)。  
//       sol.cpp と naive.cpp はそれぞれこの定義に従い答えを算出する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        const int N = 5000;
        const int Q = 100000;
        printf("1\n\n%d %d\n", N, Q);
        for (int it = 0; it < Q; ++it) {
            int t = rng() % 3 + 1;          // 1,2,3
            int i = N;
            int k;
            if (t == 3) k = 0;
            else k = (rng() % 2) ? N : N - 1; // near maximum
            printf("%d %d %d\n", t, i, k);
        }
        return 0;
    }

    int T = rng() % 31 + 20; // 20~50
    printf("%d\n", T);

    vector<int> ns;
    ns.reserve(T);
    for (int j = 0; j < T; ++j) {
        int n = rng() % 8;          // 0~7
        ns.push_back(n);
    }

    for (int n : ns) {
        int q = rng() % 31;           // 0~30
        printf("\n%d %d\n", n, q);
        for (int it = 0; it < q; ++it) {
            int t = rng() % 3 + 1;     // 1,2,3
            int i = rng() % (n + 1);   // 0~n
            int k;
            if (t == 3) k = 0;
            else k = rng() % (i + 1);  // 0~i
            printf("%d %d %d\n", t, i, k);
        }
    }
    return 0;
}
