// 使い方: gen <seed> [big]
// 出力: 第1行は T。以降、各ケースは空行で区切られる。
// 各ケースは次の形式:
//     n m
//     u1 v1 w1
//     u2 v2 w2
//     ...
//     um vm wm
// ここで n は頂点数(1〜8、big では 1000), m は辺数, ui, vi は頂点番号(0〜n-1), wi は重み(-1e9〜1e9)。
// 重みは 64bit で出力し、int64 の範囲を超えない。グラフは有向。自己ループ・多重辺あり。大きいケース(big)では
//   1テストケースのみ、n = 1000, m = 10000。
// 答え: sol.cpp と naive.cpp は各ケースごとに
//     num den
// を出力する。num/den は最小平均重み閉路の分数で、約分済み。閉路が無い場合は "0 0" を出力する。
// すべてのテストで、sol.cpp と naive.cpp は同じ結果を返すことが保証される。

#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");

    if (big) {
        int n = 1000, m = 10000;
        printf("1\n\n");
        printf("%d %d\n", n, m);
        for (int i = 0; i < m; ++i) {
            int u = rng() % n;
            int v = rng() % n;
            long long w = (long long)(rng() % 2000000001ULL) - 1000000000LL; // -1e9 .. 1e9
            printf("%d %d %lld\n", u, v, w);
        }
        return 0;
    }

    // 小規模テストケースの数 (20〜50)
    int T = 30;
    printf("%d\n", T);

    for (int tc = 0; tc < T; ++tc) {
        printf("\n"); // 各ケース前の空行

        int n, m;
        vector<tuple<int, int, long long>> edges;
        int cat = rng() % 7; // 0:空,1:自己ループ,2:重複辺,3:完全,4:星,5:パス,6:ランダム

        switch (cat) {
        case 0: // 空グラフ
            n = 1 + rng() % 8;
            m = 0;
            break;

        case 1: // 単一自己ループ
            n = 1;
            m = 1;
            edges.emplace_back(0, 0, (long long)(rng() % 21 - 10));
            break;

        case 2: // 重複辺
            n = 4;
            {
                long long w1 = rng() % 21 - 10;
                long long w2 = rng() % 21 - 10;
                long long w3 = rng() % 21 - 10;
                long long w4 = rng() % 21 - 10;
                long long w5 = rng() % 21 - 10;
                edges.emplace_back(0, 1, w1);
                edges.emplace_back(0, 1, w2);
                edges.emplace_back(1, 2, w3);
                edges.emplace_back(2, 3, w4);
                edges.emplace_back(3, 0, w5);
            }
            m = (int)edges.size();
            break;

        case 3: // 完全有向グラフ (4 頂点)
            n = 4;
            for (int u = 0; u < n; ++u)
                for (int v = 0; v < n; ++v)
                    edges.emplace_back(u, v, (long long)(rng() % 21 - 10));
            m = (int)edges.size();
            break;

        case 4: // 星状 (5 頂点)
            n = 5;
            for (int i = 1; i < n; ++i) {
                long long w1 = rng() % 21 - 10;
                long long w2 = rng() % 21 - 10;
                edges.emplace_back(0, i, w1);
                edges.emplace_back(i, 0, w2);
            }
            m = (int)edges.size();
            break;

        case 5: // パス（閉路なし）
            n = 5;
            for (int i = 0; i < n - 1; ++i)
                edges.emplace_back(i, i + 1, (long long)(rng() % 21 - 10));
            m = (int)edges.size();
            break;

        case 6: // ランダム密集
        default:
            n = 1 + rng() % 8;
            int maxEdges = n * n; // 自己ループ込み
            m = rng() % (maxEdges + 1);
            for (int i = 0; i < m; ++i) {
                int u = rng() % n;
                int v = rng() % n;
                long long w = rng() % 21 - 10;
                edges.emplace_back(u, v, w);
            }
            break;
        }

        printf("%d %d\n", n, m);
        for (auto &e : edges) {
            int u, v; long long w;
            tie(u, v, w) = e;
            printf("%d %d %lld\n", u, v, w);
        }
    }

    return 0;
}
