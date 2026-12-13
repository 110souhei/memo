#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/rolling-hash-2d.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if(!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int H, W;
        cin >> H >> W;
        vector<string> grid(H);
        for (int i = 0; i < H; ++i) cin >> grid[i];
        int h, w;
        cin >> h >> w;
        vector<string> pat(h);
        for (int i = 0; i < h; ++i) cin >> pat[i];

        vector<pair<int,int>> ans = find_2d(grid, pat);
        sort(ans.begin(), ans.end(),
             [](const P& a, const P& b){ return a.first < b.first || (a.first==b.first && a.second < b.second); });

        cout << ans.size() << "\n";
        for (auto [r, c] : ans) {
            cout << r << " " << c << "\n";
        }
    }
    return 0;
}
