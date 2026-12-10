// 使い方: gen <seed>
// 出力: s / t / q / 「l1 r1 l2 r2」(q 行、[l1, r1) は s、[l2, r2) は t の区間)
// 等しい部分文字列がよく出るように文字の種類は少なめ
#include <bits/stdc++.h>
using namespace std;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    int k = 1 + rng() % 3;
    auto rs = [&](int n) { string s; for (int i = 0; i < n; i++) s += char('a' + rng() % k); return s; };
    string s = rs(1 + rng() % 60), t = rng() % 2 ? s : rs(1 + rng() % 60);
    int q = 300;
    printf("%s\n%s\n%d\n", s.c_str(), t.c_str(), q);
    for (int i = 0; i < q; i++) {
        int l1 = rng() % (s.size() + 1), r1 = rng() % (s.size() + 1);
        if (l1 > r1) swap(l1, r1);
        int len = r1 - l1;
        int l2, r2;
        if (rng() % 2 && len <= (int)t.size()) {
            l2 = rng() % (t.size() - len + 1), r2 = l2 + len;
        } else {
            l2 = rng() % (t.size() + 1), r2 = rng() % (t.size() + 1);
            if (l2 > r2) swap(l2, r2);
        }
        printf("%d %d %d %d\n", l1, r1, l2, r2);
    }
}
