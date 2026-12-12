// 使い方: gen <seed>
// 出力: T / 各ケース「N / a_1 ... a_N (0 以上 25 以下) / k n」
// 列は分解・巡回シフト・接尾辞用、k n は Lyndon 語の列挙と de Bruijn 列用
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        int N = t == 0 ? 0 : t == 1 ? 1 : 1 + rng() % (rng() % 2 ? 10 : 40);
        int sigma = rng() % 5 == 0 ? 26 : 1 + rng() % 4, type = rng() % 8;
        vector<int> a(N);
        for (auto& x : a) x = rng() % sigma;
        if (type == 0) fill(a.begin(), a.end(), (int)(rng() % 26));   // 全部同じ
        if (type == 1) sort(a.begin(), a.end());
        if (type == 2) sort(a.rbegin(), a.rend());
        if (type == 3 || type == 4) {   // 短い列の繰り返し (途中で切れることもある)
            int p = 1 + rng() % 6;
            if (type == 3) {
                N = p * (1 + rng() % 6);
                a.resize(N);
            }
            for (int i = p; i < N; i++) a[i] = a[i - p];
        }
        if (type == 5) {   // 繰り返しを 1 か所だけ変える
            int p = 1 + rng() % 4;
            for (int i = p; i < N; i++) a[i] = a[i - p];
            if (N > 0) a[rng() % N] = rng() % sigma;
        }
        if (type == 6) {   // Fibonacci 文字列 (巡回させることもある)
            vector<int> x = {1}, y = {0};
            while ((int)y.size() < N) {
                auto z = y;
                z.insert(z.end(), x.begin(), x.end());
                x = y, y = z;
            }
            if (rng() % 2) rotate(y.begin(), y.begin() + rng() % y.size(), y.end());
            copy(y.begin(), y.begin() + N, a.begin());
        }
        printf("%d\n", N);
        for (int i = 0; i < N; i++) printf("%d%c", a[i], i + 1 < N ? ' ' : '\n');

        // k^n <= 600
        int k = rng() % 12 == 0 ? 0 : 1 + rng() % 6, n = 0;
        if (rng() % 12 != 0) {
            int mx = 0;
            for (long long p = k; p <= 600 && mx < 10; p *= k) mx++;
            n = 1 + rng() % mx;
        }
        printf("%d %d\n", k, n);
    }
}
