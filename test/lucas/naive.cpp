// n <= 150 はパスカルの三角形を mod p で作る。大きい n は "ok" を出すだけ (検算は解答側)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int p, q;
        cin >> p >> q;
        vector<vector<int>> c(151, vector<int>(151, 0));
        for (int n = 0; n <= 150; n++) {
            c[n][0] = 1 % p;
            for (int k = 1; k <= n; k++) c[n][k] = (c[n - 1][k - 1] + c[n - 1][k]) % p;
        }
        while (q--) {
            ll n, k;
            cin >> n >> k;
            if (n <= 150) printf("%d\n", k < 0 || k > n ? 0 : c[n][k]);
            else puts("ok");
        }
    }
}
