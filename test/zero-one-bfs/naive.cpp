// ベルマンフォード
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, k;
        cin >> n >> m >> k;
        vector<int> src(k);
        for (auto& s : src) cin >> s;
        vector<array<int, 3>> es(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2];
        for (int mode = 0; mode < 2; mode++) {
            vector<int> d(n, INT_MAX);
            if (mode == 0) for (int s : src) d[s] = 0;
            else d[src[0]] = 0;
            for (int it = 0; it < n; it++)
                for (auto& e : es) if (d[e[0]] != INT_MAX) d[e[1]] = min(d[e[1]], d[e[0]] + e[2]);
            for (int x : d) printf("%d ", x == INT_MAX ? -1 : x);
            printf("\n");
        }
    }
}
