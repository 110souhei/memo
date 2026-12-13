#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/minkowski-sum.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n1, n2;
        cin >> n1 >> n2;
        vector<pair<ll,ll>> P(n1), Q(n2);
        for (auto& [x, y] : P) cin >> x >> y;
        for (auto& [x, y] : Q) cin >> x >> y;
        vector<pair<ll,ll>> R = minkowski_sum(P, Q);
        cout << (int)R.size() << '\n';
        for (auto const& [x, y] : R) cout << x << ' ' << y << '\n';
    }
    return 0;
}
