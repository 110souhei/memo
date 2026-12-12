// 使い方: gen <seed>
// 出力: T / 各ケース「n m」「a の n 個」「b の m 個」 (値は 0 以上 10^9 以下)
// 値の種類: 2、26、10^9 以下の乱数 K 個、少数の頻出値 + 10^9 以下の乱数。b は独立・a と同じ・a を少し変えたもの
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 40;
    printf("%d\n", T);
    auto len = [&]() -> int {
        int r = rng() % 10;
        if (r == 0) return rng() % 2;
        if (r <= 3) return rng() % 11;
        if (r <= 5) return 64 * (1 + rng() % 4) - 1 + rng() % 3;
        if (r <= 8) return rng() % 201;
        return rng() % 701;
    };
    while (T--) {
        int kind = rng() % 4;
        vector<long long> pool;
        if (kind == 0) pool = {0, 1};
        else if (kind == 1) for (int c = 0; c < 26; c++) pool.push_back(c);
        else {
            int K = vector<int>{2, 5, 50, 1000}[rng() % 4];
            if (kind == 3) K = 3;
            for (int i = 0; i < K; i++) pool.push_back(rng() % 1000000001);
        }
        auto draw = [&]() -> long long {
            if (kind == 3 && rng() % 4 == 0) return rng() % 1000000001;
            return pool[rng() % pool.size()];
        };
        int n = len(), m = len();
        vector<long long> a(n), b;
        for (auto& x : a) x = draw();
        int how = rng() % 4;
        if (how == 0) {
            b.resize(m);
            for (auto& x : b) x = draw();
        } else if (how == 1) {
            b = a;
        } else {
            int p = how == 2 ? 5 : 30;  // 変える割合 (%)
            for (auto x : a) {
                int r = rng() % 100;
                if (r < p / 3) continue;
                if (r < p * 2 / 3) b.push_back(draw());
                else if (r < p) b.push_back(draw()), b.push_back(x);
                else b.push_back(x);
            }
        }
        printf("%d %d\n", (int)a.size(), (int)b.size());
        for (size_t i = 0; i < a.size(); i++) printf("%lld%c", a[i], i + 1 == a.size() ? '\n' : ' ');
        if (a.empty()) puts("");
        for (size_t i = 0; i < b.size(); i++) printf("%lld%c", b[i], i + 1 == b.size() ? '\n' : ' ');
        if (b.empty()) puts("");
    }
}
