// 愚直解: キーの multiset から最小を取り出す
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int q;
        scanf("%d", &q);
        multiset<unsigned long long> s;
        for (int i = 0; i < q; i++) {
            int t;
            scanf("%d", &t);
            if (t == 0) {
                unsigned long long x;
                scanf("%llu", &x);
                s.insert(x);
            } else if (t == 1) {
                printf("%llu\n", *s.begin());
                s.erase(s.begin());
            } else {
                printf("%d\n", (int)s.size());
            }
        }
    }
}
