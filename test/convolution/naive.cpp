// 全ての組 (i, j) を __int128 で足す
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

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
        if (n == 0 || m == 0) {
            printf("0:\n");
            continue;
        }
        vector<__int128> c(n + m - 1, 0);
        for (int i = 0; i < n; i++) for (int j = 0; j < m; j++) c[i + j] += (__int128)a[i] * b[j];
        printf("%d:", n + m - 1);
        for (auto x : c) printf(" %lld", md == 0 ? (ll)x : (ll)(x % md));
        printf("\n");
    }
}
