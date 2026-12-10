#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/floor-sum.hpp"

// floor_sum と、a / m, b / (-m) などの floor_div / ceil_div
int main() {
    int T;
    cin >> T;
    while (T--) {
        ll n, m, a, b;
        cin >> n >> m >> a >> b;
        printf("%lld %lld %lld %lld %lld\n", floor_sum(n, m, a, b), floor_div(a, m), ceil_div(a, m), floor_div(b, -m), ceil_div(b, -m));
    }
}
