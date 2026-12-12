#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        if (n > 0) cin >> s;
        // p が s[l, r) の最小周期か
        auto has_period = [&](int p, int l, int r) {
            for (int i = l; i + p < r; i++) {
                if (s[i] != s[i + p]) return false;
            }
            return true;
        };
        auto check = [&](int p, int l, int r) {
            if (l < 0 || r > n || r - l < 2 * p) return false;
            if (!has_period(p, l, r)) return false;
            for (int q = 1; q < p; q++) {
                if (has_period(q, l, r)) return false;
            }
            return true;
        };
        vector<array<int, 3>> runs;
        for (int p = 1; p <= n; p++) {
            for (int l = 0; l < n; l++) {
                for (int r = l + 1; r <= n; r++) {
                    if (check(p, l, r) && !check(p, l - 1, r) && !check(p, l, r + 1)) runs.push_back({p, l, r});
                }
            }
        }
        long long tandem = 0;
        for (int l = 0; l < n; l++) {
            for (int h = 1; l + 2 * h <= n; h++) {
                if (s.substr(l, h) == s.substr(l + h, h)) tandem++;
            }
        }
        printf("%d %lld\n", (int)runs.size(), tandem);
        for (auto [p, l, r] : runs) printf("%d %d %d\n", p, l, r);
    }
}
