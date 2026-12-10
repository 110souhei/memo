// 割り当てを 2^n 通り全部試す
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<array<int, 4>> cs(m);
        for (auto& c : cs) cin >> c[0] >> c[1] >> c[2] >> c[3];
        bool ok = false;
        for (int S = 0; S < (1 << n) && !ok; S++) {
            bool all = true;
            for (auto& c : cs) if ((S >> c[0] & 1) != c[1] && (S >> c[2] & 1) != c[3]) all = false;
            ok = all;
        }
        puts(ok ? "YES" : "NO");
    }
}
