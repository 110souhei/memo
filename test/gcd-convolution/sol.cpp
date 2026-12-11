#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/gcd-convolution.hpp"

void print(const vector<ll>& v) {
    for (int i = 1; i < (int)v.size(); i++) printf("%lld ", v[i]);
    printf("\n");
}

// 出力: a の multiple_zeta / multiple_mobius / divisor_zeta / divisor_mobius、
// gcd_convolution(a, b)、lcm_convolution(a, b) を 1 行ずつ (添字 1 から)。
// 添字 0 に入れた値が無視されるか、逆変換で元に戻るかも確かめる
int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<ll> a(n + 1), b(m + 1);
        for (int i = 1; i <= n; i++) cin >> a[i];
        for (int i = 1; i <= m; i++) cin >> b[i];
        a[0] = 12345, b[0] = -678;

        auto f = a;
        multiple_zeta(f);
        print(f);
        multiple_mobius(f);
        if (f != a) puts("BAD multiple round trip");
        f = a;
        multiple_mobius(f);
        print(f);
        if (f[0] != a[0]) puts("BAD multiple index 0");
        multiple_zeta(f);
        if (f != a) puts("BAD multiple round trip 2");

        f = a;
        divisor_zeta(f);
        print(f);
        divisor_mobius(f);
        if (f != a) puts("BAD divisor round trip");
        f = a;
        divisor_mobius(f);
        print(f);
        if (f[0] != a[0]) puts("BAD divisor index 0");
        divisor_zeta(f);
        if (f != a) puts("BAD divisor round trip 2");

        int k = max(n, m);
        for (auto& c : {gcd_convolution(a, b), lcm_convolution(a, b)}) {
            if ((int)c.size() != k + 1 || c[0] != 0) puts("BAD size or c[0]");
            print(c);
        }
        if (n == 0 && m == 0) {
            vector<ll> e;
            multiple_zeta(e), multiple_mobius(e), divisor_zeta(e), divisor_mobius(e);
            if (!e.empty() || !gcd_convolution(e, e).empty() || !lcm_convolution(e, e).empty()) puts("BAD empty");
        }
    }
}
