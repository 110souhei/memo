// 愚直解: ヒープごとに multiset を持つ。併合は全要素を移し、加算は全要素を作り直す
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int K, q;
        scanf("%d %d", &K, &q);
        vector<multiset<long long>> s(K);
        while (q--) {
            int t, h;
            scanf("%d %d", &t, &h);
            if (t == 0) {
                long long x;
                scanf("%lld", &x);
                s[h].insert(x);
            } else if (t == 1) {
                printf("%lld\n", *s[h].begin());
                s[h].erase(s[h].begin());
            } else if (t == 2) {
                int b;
                scanf("%d", &b);
                for (long long x : s[b]) s[h].insert(x);
                s[b].clear();
            } else if (t == 3) {
                long long x;
                scanf("%lld", &x);
                multiset<long long> nx;
                for (long long v : s[h]) nx.insert(v + x);
                s[h] = nx;
            } else {
                printf("%d\n", (int)s[h].size());
            }
        }
    }
}
