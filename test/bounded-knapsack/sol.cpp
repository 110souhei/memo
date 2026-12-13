#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/bounded-knapsack.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int W, n;
        cin >> W >> n;
        vector<array<long long,3>> items;
        items.reserve(n);
        for (int i = 0; i < n; ++i) {
            long long w, v, c;
            cin >> w >> v >> c;
            items.push_back({w, v, c});
        }
        auto dp = bounded_knapsack(W, items);
        for (int i = 0; i <= W; ++i) {
            if (i) cout << ' ';
            cout << dp[i];
        }
        cout << '\n';
    }
    return 0;
}
