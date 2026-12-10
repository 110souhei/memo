// 使い方: gen <seed>
// 出力: T / 各行「a p」(p は 3000 未満の素数、a は 0 以上 3p 未満)。p - 1 が 2 で何度も割れる素数 (257, 769, 1153, 2113 など) も混ぜる
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    vector<int> ps;
    for (int x = 2; x < 3000; x++) {
        bool ok = true;
        for (int d = 2; d * d <= x; d++) if (x % d == 0) ok = false;
        if (ok) ps.push_back(x);
    }
    vector<int> deep = {2, 3, 5, 17, 97, 193, 257, 641, 769, 1153, 2113};
    int T = 300;
    printf("%d\n", T);
    while (T--) {
        int p = rng() % 3 ? ps[rng() % ps.size()] : deep[rng() % deep.size()];
        long long a = rng() % (3LL * p);
        if (rng() % 3 == 0) { long long x = rng() % p; a = x * x % p; }   // 解があるものを多めに
        printf("%lld %d\n", a, p);
    }
}
