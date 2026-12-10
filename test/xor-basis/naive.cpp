// 作れる値を全部 set で持つ
#include <bits/stdc++.h>
using namespace std;
typedef unsigned long long ull;
typedef long long ll;

int main() {
    int q;
    cin >> q;
    set<ull> s = {0};
    while (q--) {
        int t;
        ull x;
        cin >> t >> x;
        if (t == 0) {
            if (s.count(x)) puts("0");
            else {
                set<ull> ns = s;
                for (ull y : s) ns.insert(y ^ x);
                s = ns;
                puts("1");
            }
        } else if (t == 1) printf("%d\n", (int)s.count(x));
        else if (t == 2 || t == 3) {
            ull r = x ^ *s.begin();
            for (ull y : s) r = t == 2 ? max(r, x ^ y) : min(r, x ^ y);
            printf("%llu\n", r);
        } else {
            if (x < s.size()) printf("%llu\n", *next(s.begin(), x));
            else puts("-1");
        }
    }
}
