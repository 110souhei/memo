// x_s = 0 に固定し、ほかの変数を [-K, K] で総当たりする (K = 2 * sum|w| + 2)
// 解があれば [-sum, sum] の中にもあり、上限がなければ x_t > sum にできる
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, s, t;
        cin >> n >> m >> s >> t;
        vector<array<int, 3>> cs(m);
        int sum = 0;
        for (auto& c : cs) cin >> c[0] >> c[1] >> c[2], sum += abs(c[2]);
        int K = 2 * sum + 2;
        vector<int> x(n, 0), free;
        for (int i = 0; i < n; i++) if (i != s) free.push_back(i);
        bool found = false;
        int best = INT_MIN;
        function<void(int)> rec = [&](int k) {
            if (k == (int)free.size()) {
                for (auto& c : cs) if (x[c[1]] - x[c[0]] > c[2]) return;
                found = true;
                best = max(best, x[t]);
                return;
            }
            for (int v = -K; v <= K; v++) x[free[k]] = v, rec(k + 1);
        };
        rec(0);
        if (!found) puts("NO");
        else if (best > sum) puts("INF");
        else printf("%d\n", best);
    }
}
