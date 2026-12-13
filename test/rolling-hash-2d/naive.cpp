// 2D パターン一致を全探索で実装する（ブレインフォース）
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int H, W;
        cin >> H >> W;
        vector<string> grid(H);
        for (int i = 0; i < H; ++i) cin >> grid[i];
        int h, w;
        cin >> h >> w;
        vector<string> pat(h);
        for (int i = 0; i < h; ++i) cin >> pat[i];
        
        vector<pair<int,int>> ans;
        if (H >= h && W >= w) {
            for (int r = 0; r <= H - h; ++r) {
                for (int c = 0; c <= W - w; ++c) {
                    bool ok = true;
                    // empty pattern matches automatically
                    if (h > 0 && w > 0) {
                        for (int i = 0; i < h && ok; ++i) {
                            for (int j = 0; j < w; ++j) {
                                if (pat[i][j] != grid[r + i][c + j]) {
                                    ok = false;
                                    break;
                                }
                            }
                        }
                    }
                    if (ok) ans.emplace_back(r, c);
                }
            }
        }
        cout << ans.size() << '\n';
        for (auto [r, c] : ans) cout << r << ' ' << c << '\n';
    }
    return 0;
}
