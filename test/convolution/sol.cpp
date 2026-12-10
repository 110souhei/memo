#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/convolution.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        ll md;
        cin >> n >> m >> md;
        vector<ll> a(n), b(m);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;
        auto c = md == 0 ? convolution_ll(a, b) : convolution(a, b, md);
        printf("%d:", (int)c.size());
        for (ll x : c) printf(" %lld", x);
        printf("\n");
    }
}
