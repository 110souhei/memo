#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/subset-convolution.hpp"

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n;
        scanf("%d", &n);
        vector<ll> f(1 << n), g(1 << n);
        for (auto& x : f) scanf("%lld", &x);
        for (auto& x : g) scanf("%lld", &x);
        vector<ll> h = subset_convolution(f, g);
        for (int i = 0; i < (1 << n); i++) printf("%lld%c", h[i], i + 1 == (1 << n) ? '\n' : ' ');
    }
}
