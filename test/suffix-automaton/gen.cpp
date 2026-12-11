// 使い方: gen <seed>
// 出力: T / 各ケース「S / t / k / q_1 ... q_k」(文字は a から c、S や t が空なら "-")
// S はランダム、同じ文字ばかり、周期的、フィボナッチ文字列のどれか
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int T = 30;
    printf("%d\n", T);
    while (T--) {
        int a = 1 + rng() % 3;
        auto rs = [&](int n) { string s; for (int i = 0; i < n; i++) s += char('a' + rng() % a); return s; };
        int n = rng() % 5 == 0 ? rng() % 3 : rng() % 50;
        string s;
        int type = rng() % 6;
        if (type == 0) {
            s = string(n, 'a' + rng() % a);
        } else if (type == 1) {
            string u = rs(1 + rng() % 4);
            while ((int)s.size() < n) s += u;
            s.resize(n);
        } else if (type == 2) {
            string x = "a", y = "ab";
            while ((int)y.size() < n) { string z = y + x; x = y; y = z; }
            s = y.substr(0, n);
        } else {
            s = rs(n);
        }
        string t = rs(rng() % 40);
        int k = 1 + rng() % 6;
        printf("%s\n%s\n%d\n", s.empty() ? "-" : s.c_str(), t.empty() ? "-" : t.c_str(), k);
        for (int i = 0; i < k; i++) {
            string q;
            if (!s.empty() && rng() % 2) {
                int l = rng() % s.size(), r = rng() % s.size();
                if (l > r) swap(l, r);
                q = s.substr(l, min(r - l + 1, 1 + (int)(rng() % 8)));
            } else {
                q = rs(1 + rng() % 5);
            }
            printf("%s ", q.c_str());
        }
        printf("\n");
    }
}
