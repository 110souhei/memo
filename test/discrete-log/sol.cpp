#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/discrete-log.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll x, y, m;
        cin >> x >> y >> m;
        printf("%lld\n", discrete_log(x, y, m));
    }
}
