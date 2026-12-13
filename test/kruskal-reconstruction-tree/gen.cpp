// 使い方: gen <seed> [big]
// 出力: T / 各ケース「n m / m 行 (u v w) / q / q 行 (type u v)」。タイプ1でconnected、タイプ2でbottleneck。タイプは1≦type≦2。タイプ1なら答えは「1(接続)／0(非接続)」、タイプ2なら答えは「-1(非接続)／最小の最大辺の重み」。
// 答え: sol.cpp と naive.cpp はそれぞれ読み込み、各クエリについて上記値を順に出力する。
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    bool big = (argc > 2 && string(argv[2]) == "big");
    if (big) {
        cout << 1 << "\n\n";
        const int n = 200000, m = 200000, q = 200000;
        cout << n << ' ' << m << "\n";
        for (int i = 0; i < m; ++i) {
            int u = rng() % n;
            int v = rng() % n;
            long long w = rng() % 1000000001LL;  // 0 .. 1e9
            cout << u << ' ' << v << ' ' << w << "\n";
        }
        cout << q << "\n";
        for (int i = 0; i < q; ++i) {
            int type = rng() % 2 + 1;
            int u = rng() % n;
            int v = rng() % n;
            cout << type << ' ' << u << ' ' << v << "\n";
        }
        return 0;
    }

    int T = rng() % 31 + 20;  // 20 .. 50
    cout << T << "\n";
    while (T--) {
        cout << "\n";  // 空行

        int n, type_case = rng() % 10;
        auto randv = [&]() { return rng() % n; };
        vector<tuple<int, int, long long>> edges;

        switch (type_case) {
            case 0:  // 単一頂点
                n = 1;
                edges.clear();
                break;

            case 1:  // 小規模ランダム（自己ループ・多重辺あり）
                n = rng() % 8 + 1;  // 1 .. 8
                {
                    int m = rng() % 10 + 1;
                    for (int i = 0; i < m; ++i) {
                        int u = rng() % n;
                        int v = rng() % n;
                        long long w = rng() % 11;  // 0 .. 10
                        edges.emplace_back(u, v, w);
                    }
                }
                break;

            case 2:  // パス
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    vector<int> order(n);
                    iota(order.begin(), order.end(), 0);
                    shuffle(order.begin(), order.end(), rng);
                    for (int i = 0; i + 1 < n; ++i) {
                        int u = order[i], v = order[i + 1];
                        long long w = rng() % 11;
                        edges.emplace_back(u, v, w);
                    }
                }
                break;

            case 3:  // 星
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    for (int i = 1; i < n; ++i) {
                        int w = rng() % 11;
                        edges.emplace_back(0, i, w);
                    }
                }
                break;

            case 4:  // 完全グラフ（小）
                n = rng() % 5 + 3;  // 3 .. 7
                {
                    for (int u = 0; u < n; ++u)
                        for (int v = u + 1; v < n; ++v) {
                            long long w = rng() % 11;
                            edges.emplace_back(u, v, w);
                        }
                }
                break;

            case 5:  // 多重辺
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    int base = max(1, n - 1);
                    for (int i = 0; i < base; ++i) {
                        int u = i % n, v = (i + 1) % n;
                        long long w = rng() % 11;
                        edges.emplace_back(u, v, w);
                    }
                    for (int i = 0; i < 3; ++i) {
                        int u = rng() % n, v = rng() % n;
                        long long w = rng() % 11;
                        edges.emplace_back(u, v, w);
                    }
                }
                break;

            case 6:  // 自己ループ
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    int m = rng() % 5 + 2;
                    for (int i = 0; i < m; ++i) {
                        int u = rng() % n;
                        long long w = rng() % 11;
                        edges.emplace_back(u, u, w);
                    }
                }
                break;

            case 7:  // 2 つの別々のコンポーネント
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    int n1 = n / 2;
                    int n2 = n - n1;
                    for (int i = 0; i + 1 < n1; ++i) {
                        long long w = rng() % 11;
                        edges.emplace_back(i, i + 1, w);
                    }
                    for (int i = n1; i + 1 < n; ++i) {
                        long long w = rng() % 11;
                        edges.emplace_back(i, i + 1, w);
                    }
                }
                break;

            case 8:  // 全ての辺に同じ重み（タイル）
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    for (int i = 0; i + 1 < n; ++i)
                        edges.emplace_back(i, i + 1, 5);
                }
                break;

            case 9:  // 極端な重み (10^9 など)
                n = rng() % 8 + 3;  // 3 .. 10
                {
                    for (int i = 0; i + 1 < n; ++i) {
                        long long w = (i % 2 == 0) ? 1000000000LL : 500000000LL;
                        edges.emplace_back(i, i + 1, w);
                    }
                }
                break;
        }

        int m = edges.size();
        cout << n << ' ' << m << "\n";
        for (auto [u, v, w] : edges) cout << u << ' ' << v << ' ' << w << "\n";

        int q = rng() % (2 * n) + 1;  // 1 .. 2n
        cout << q << "\n";
        for (int i = 0; i < q; ++i) {
            int type = rng() % 2 + 1;          // 1 or 2
            int u = rng() % n, v = rng() % n; // 0-indexed
            cout << type << ' ' << u << ' ' << v << "\n";
        }
    }
    return 0;
}
