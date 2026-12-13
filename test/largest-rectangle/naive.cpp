// 直感的に全長方形を列挙して最大面積を求める

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type;
        cin >> type;
        if (type == 1) { // histogram
            int n;
            cin >> n;
            vector<long long> h(n);
            for (int i = 0; i < n; ++i) cin >> h[i];
            long long best = 0;
            for (int l = 0; l < n; ++l) {
                long long minh = h[l];
                for (int r = l; r < n; ++r) {
                    minh = min(minh, h[r]);
                    long long area = minh * (r - l + 1);
                    if (area > best) best = area;
                }
            }
            cout << best << '\n';
        } else { // grid
            int H, W;
            cin >> H >> W;
            vector<string> g(H);
            for (int i = 0; i < H; ++i) {
                if (W > 0) cin >> g[i];
                else g[i] = "";
            }
            long long best = 0;
            for (int i1 = 0; i1 < H; ++i1) for (int j1 = 0; j1 < W; ++j1) {
                if (g[i1][j1] != '.') continue;
                for (int i2 = i1; i2 < H; ++i2) for (int j2 = j1; j2 < W; ++j2) {
                    bool ok = true;
                    for (int i = i1; i <= i2 && ok; ++i) {
                        for (int j = j1; j <= j2; ++j) {
                            if (g[i][j] != '.') {
                                ok = false;
                                break;
                            }
                        }
                    }
                    if (ok) {
                        long long area = (long long)(i2 - i1 + 1) * (j2 - j1 + 1);
                        if (area > best) best = area;
                    }
                }
            }
            cout << best << '\n';
        }
    }
    return 0;
}
