// 使い方: naive.cpp は各クエリに対して矩形内の最小値を
//   すべてのセルを確認して求め、結果を出力する。

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int H, W, Q;
        cin >> H >> W >> Q;
        vector<vector<long long>> a(H, vector<long long>(W));
        for (int i = 0; i < H; ++i)
            for (int j = 0; j < W; ++j)
                cin >> a[i][j];
        for (int q = 0; q < Q; ++q) {
            int r1, c1, r2, c2;
            cin >> r1 >> c1 >> r2 >> c2;
            long long ans = LLONG_MAX;
            for (int r = r1; r < r2; ++r)
                for (int c = c1; c < c2; ++c)
                    if (a[r][c] < ans) ans = a[r][c];
            cout << ans << '\n';
        }
    }
    return 0;
}
