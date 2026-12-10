#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/mod-sqrt.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        ll a, p;
        cin >> a >> p;
        printf("%lld\n", mod_sqrt(a, p));
    }
}
