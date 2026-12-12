// 使い方: gen <seed>
// 出力: T / 各ケース「N Q / a_0 ... a_{N-1} / l r (Q 行、0 <= l <= r <= N)」
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    for (int t = 0; t < T; t++) {
        // N = 0, 1 と平方数の前後を必ず入れ、ときどき大きくする
        int n;
        if (t < 2) n = t;
        else if (t < 6) { int s = 2 + rng() % 8; n = s * s + (int)(rng() % 3) - 1; }
        else if (t < 8) n = 200 + rng() % 200;
        else n = 1 + rng() % 40;
        // 値の種類の数: 1 (全部同じ)、少ない、sqrt 程度、多い
        int k;
        switch (rng() % 5) {
            case 0: k = 1; break;
            case 1: k = 2; break;
            case 2: k = 3 + rng() % 3; break;
            case 3: k = 1 + (int)sqrt(n); break;
            default: k = n + 1;
        }
        // 値の大きさ: 小さい / 負を含む / 10^18 程度
        vector<long long> vals(k);
        int big = rng() % 3;
        for (auto& v : vals) {
            if (big == 0) v = rng() % (2 * k);
            else if (big == 1) v = (long long)(rng() % (2 * k + 1)) - k;
            else v = (long long)(rng() % 2000000000000000001ull) - 1000000000000000000ll;
        }
        // 並び: 一様 / 同じ値が続く / 周期的 / 全部異なる
        vector<long long> a(n);
        int kind = rng() % 4;
        for (int i = 0; i < n; i++) {
            if (kind == 1 && i && rng() % 4) a[i] = a[i - 1];
            else if (kind == 2) a[i] = vals[i % k];
            else a[i] = vals[rng() % k];
        }
        if (kind == 3 && rng() % 2) {
            for (int i = 0; i < n; i++) a[i] = i - n / 2;
            shuffle(a.begin(), a.end(), rng);
        }
        vector<pair<int, int>> qs;
        if (n <= 12) {
            for (int l = 0; l <= n; l++) for (int r = l; r <= n; r++) qs.emplace_back(l, r);
        } else {
            qs.emplace_back(0, n);
            for (int i = 0; i < 100; i++) {
                int l = rng() % (n + 1), r = rng() % (n + 1);
                if (l > r) swap(l, r);
                qs.emplace_back(l, r);
            }
        }
        printf("%d %d\n", n, (int)qs.size());
        for (int i = 0; i < n; i++) printf("%lld ", a[i]);
        puts("");
        for (auto [l, r] : qs) printf("%d %d\n", l, r);
    }
}
