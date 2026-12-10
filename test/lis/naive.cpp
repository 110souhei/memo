// O(N^2) の DP と、部分列の全探索
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        for (int strict = 1; strict >= 0; strict--) {
            auto ok = [&](int x, int y) { return strict ? x < y : x <= y; };
            vector<int> e(n, 1);
            for (int i = 0; i < n; i++) for (int j = 0; j < i; j++) if (ok(a[j], a[i])) e[i] = max(e[i], e[j] + 1);
            int best = 0;
            for (int S = 0; S < (1 << n); S++) {
                int last = -1, len = 0;
                bool good = true;
                for (int i = 0; i < n; i++) {
                    if (!(S >> i & 1)) continue;
                    if (last >= 0 && !ok(a[last], a[i])) good = false;
                    last = i, len++;
                }
                if (good) best = max(best, len);
            }
            for (int x : e) printf("%d ", x);
            printf("| %d\n", best);
        }
    }
}
