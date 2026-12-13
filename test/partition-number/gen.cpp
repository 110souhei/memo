// 使い方: gen <seed> [big]
// 出力: 最初に整数 T (通常 20〜50, big のときは 1) を出力し、
//       そのあとで T 個のテストケースが続く。各テストケースの前には必ず空行が入る。
//       テストケースは 1 行だけで構成される整数 n を含む。n は通常 0〜16 などの小さな値
//       （重みを掛けて偶数確率で 0,1 が現れ、残りはランダムで 2〜10 または 8〜16 の範囲）
//       ただし big モードでは n が 100000（最大値）となる。
// 答え: 各テストケースに対し、p(0) … p(n) を 998244353 で剰余した整数列を 1 行で出力する。
//       出力は T 行で、各行はスペースで区切られた n+1 個の整数。p(0)=1 を常に含む。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        printf("1\n\n100000\n");
        return 0;
    }
    int T = rng() % 31 + 20; // 20 to 50
    printf("%d\n", T);
    vector<int> ns;
    ns.reserve(T);
    for (int i = 0; i < T; ++i) {
        int n;
        int r = rng() % 10;
        if (r < 2) {                 // ~20% chance for 0 or 1
            n = r;
        } else if (r < 5) {           // ~30% chance for small range 2~10
            n = rng() % 9 + 2;        // 2..10
        } else {                      // ~50% chance for 8~16 (to test boundary)
            n = 8 + rng() % 9;        // 8..16
        }
        ns.push_back(n);
    }
    for (int n : ns) {
        printf("\n%d\n", n);
    }
    return 0;
}
