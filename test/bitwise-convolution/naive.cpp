// 全ての組 (i, j) を足し込む
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int k;
        cin >> k;
        int n = 1 << k;
        vector<ll> a(n), b(n);
        for (auto& x : a) cin >> x;
        for (auto& x : b) cin >> x;
        vector<vector<ll>> c(4, vector<ll>(n, 0));
        for (int i = 0; i < n; i++) for (int j = 0; j < n; j++) {
            c[0][i & j] += a[i] * b[j];
            c[1][i | j] += a[i] * b[j];
            c[2][i ^ j] += a[i] * b[j];
            if ((i & j) == 0) c[3][i | j] += a[i] * b[j];
        }
        for (auto& v : c) {
            for (ll x : v) printf("%lld ", x);
            printf("\n");
        }
    }
}
