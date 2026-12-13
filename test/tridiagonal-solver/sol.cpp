#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/tridiagonal-solver.hpp"

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int type, n;
        cin >> type >> n;
        vector<double> a, b, c, d;
        a.reserve(n); b.reserve(n); c.reserve(n); d.reserve(n);
        if (n > 0) {
            for (int i = 0; i < n; ++i) {
                long long x; cin >> x; a.push_back((double)x);
            }
            for (int i = 0; i < n; ++i) {
                long long x; cin >> x; b.push_back((double)x);
            }
            for (int i = 0; i < n; ++i) {
                long long x; cin >> x; c.push_back((double)x);
            }
            for (int i = 0; i < n; ++i) {
                long long x; cin >> x; d.push_back((double)x);
            }
        }
        vector<double> x;
        if (type == 0) {
            x = solve_tridiagonal(a, b, c, d);
        } else {
            x = solve_cyclic_tridiagonal(a, b, c, d);
        }
        if (n == 0) {
            printf("\n");
            continue;
        }
        for (int i = 0; i < n; ++i) {
            if (i) printf(" ");
            printf("%.9f", x[i]);
        }
        printf("\n");
    }
    return 0;
}
