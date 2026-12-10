// 2^n 通りの塗り分けを全部試す
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<pair<int, int>> es(m);
        for (auto& [u, v] : es) cin >> u >> v;
        bool ok = false;
        for (int S = 0; S < (1 << n) && !ok; S++) {
            bool good = true;
            for (auto [u, v] : es) if ((S >> u & 1) == (S >> v & 1)) good = false;
            ok = good;
        }
        puts(ok ? "YES" : "NO");
    }
}
