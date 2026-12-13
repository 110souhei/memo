// 使い方: gen <seed> [big]
// 出力: タイプのファイルを生成する。
//   第一行にテストケース数 T を出力し、その後各ケースは空行を 1 行先行く。
//   各ケースは次の構成になる：
//     1 行目：整数 N (0〜8 か 1e7)
//     2 行目：N 個の 64bit 整数を空白区切りで書き出す。N = 0 の場合は行末だけ。  
//        これらは `read_ll()` で読み取られる。負数も含む。
//     3 行目：空白を含まない文字列 S (1〜10 文字)。これらは `read_string()` で読み取られる。
//     4 行目：空白を除いた 1 文字 C。これは `read_char()` で読み取られる。  
//   (big が指定された場合は T = 1 のみで、N は 1e7 となり、速度上限テスト用。
//     それ以外の場合は T は 20〜50 の乱数で決まる。)
//
// 答え: sol.cpp と naive.cpp は各ケースで以下を行う。
//   - `read_int()` で N を読み取り、`read_ll()` で N 個の整数を順に読み込む。  
//   - `read_string()` で文字列 S を読み込み、`read_char()` で文字 C を読み込む。  
//   - それらを同じ順序で出力する。出力は 1 行にまとめ、N 個の整数を空白で区切り、その後
//     空白を 1 つ、文字列 S、空白 1 つ、文字 C を続け、最後に改行を入れる。  
//   例：N=3, 整数 1 2 3, S="abc", C='x' なら
//     「1 2 3 abc x\n」
//   つまり sol.cpp と naive.cpp で全く同じ行列が出力される。  
//   library `Misc/fast-io.hpp` は上記読み込み・書き込みを高速に行うことを検証するために使用する。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    if (argc < 2) return 0;
    mt19937_64 rng(atoll(argv[1]));
    bool big = argc > 2 && string(argv[2]) == "big";

    if (big) {
        const int T = 1;
        const long long N = 10'000'000LL;
        printf("%d\n\n", T);
        // N
        printf("%lld\n", N);
        // N integers
        // Use a simple deterministic pattern to keep output size reasonable
        for (long long i = 0; i < N; ++i) {
            long long val = -1'000'000'000LL + (i % 2'000'000'001LL); // range [-1e9, 1e9]
            printf("%lld ", val);
        }
        printf("\n");
        // string
        printf("bigcase\n");
        // char
        printf("X\n");
        return 0;
    }

    // small cases
    uniform_int_distribution<int> distT(20, 50);
    uniform_int_distribution<int> distN(0, 8);
    uniform_int_distribution<int> distNeg(0, 1);
    uniform_int_distribution<long long> distVal(0, 10);
    uniform_int_distribution<int> distLenS(1, 10);
    uniform_int_distribution<int> distChar(0, 61);
    const string chars = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

    int T = distT(rng);
    printf("%d\n", T);
    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // empty line before case
        int N = distN(rng);
        printf("%d\n", N);
        // N integers
        for (int i = 0; i < N; ++i) {
            long long v = distVal(rng);
            if (distNeg(rng)) v = -v;
            printf("%lld ", v);
        }
        printf("\n");
        // string S
        int lenS = distLenS(rng);
        for (int i = 0; i < lenS; ++i) {
            char ch = chars[distChar(rng)];
            putchar(ch);
        }
        printf("\n");
        // char C
        char C = chars[distChar(rng)];
        putchar(C);
        putchar('\n');
    }
    return 0;
}
