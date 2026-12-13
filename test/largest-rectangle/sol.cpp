#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/largest-rectangle.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type;
        cin >> type;          // 1: histogram, 2: grid
        if (type == 1) {      // histogram
            int n;
            cin >> n;
            vector<long long> h;
            h.reserve(n);
            for (int i = 0; i < n; ++i) {
                long long x;
                cin >> x;
                h.push_back(x);
            }
            long long ans = largest_rectangle(h);
            cout << ans << "\n";
        } else {              // grid
            int H, W;
            cin >> H >> W;
            string dummy;
            getline(cin, dummy);    // consume endline after W
            vector<string> g;
            g.reserve(H);
            for (int i = 0; i < H; ++i) {
                string row;
                getline(cin, row);
                g.push_back(row);
            }
            long long ans = largest_rectangle_grid(g);
            cout << ans << "\n";
        }
    }
    return 0;
}
