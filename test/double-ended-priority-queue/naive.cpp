// 愚直解: 毎回整列し直す vector の両端を見る
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int mode, n, q;
        cin >> mode >> n >> q;
        vector<int> a(n);
        for (auto& x : a) cin >> x;
        auto sort_all = [&]() {
            sort(a.begin(), a.end());
            if (mode == 1) reverse(a.begin(), a.end());
        };
        auto pop = [&](bool low) {
            printf("%d\n", low ? a.front() : a.back());
            a.erase(low ? a.begin() : a.end() - 1);
        };
        auto state = [&]() {
            sort_all();
            printf("%d %d", (int)a.size(), (int)a.empty());
            if (!a.empty()) printf(" %d %d", a.front(), a.back());
            puts("");
        };
        state();
        while (q--) {
            int t, x;
            cin >> t;
            if (t == 0) {
                cin >> x;
                a.push_back(x);
            } else {
                pop(t == 1);
            }
            state();
        }
        while (!a.empty()) pop(a.size() % 3 != 0);
    }
}
