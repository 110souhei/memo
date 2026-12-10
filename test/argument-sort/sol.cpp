// argument-sort.hpp を使った解。
// 出力: N <= 100 なら N 行の 0/1 (i 行 j 文字目が arg_less(p_i, p_j))、続けて argument_sort した点を 1 行ずつ
#include <bits/stdc++.h>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Geometry/argument-sort.hpp"

int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> ps(n);
    for (auto& [x, y] : ps) cin >> x >> y;

    if (n <= 100) {
        rep(i, n) {
            string s;
            rep(j, n) s += arg_less(ps[i], ps[j]) ? '1' : '0';
            cout << s << '\n';
        }
    }

    auto sorted = ps;
    argument_sort(sorted);
    for (auto [x, y] : sorted) cout << x << ' ' << y << '\n';
}
