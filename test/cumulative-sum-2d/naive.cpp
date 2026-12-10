#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int h, w;
    cin >> h >> w;
    vector<vector<ll>> a(h, vector<ll>(w));
    for (auto& row : a) for (auto& x : row) cin >> x;
    int q;
    cin >> q;
    while (q--) {
        int i1, j1, i2, j2;
        cin >> i1 >> j1 >> i2 >> j2;
        ll s = 0;
        for (int i = i1; i < i2; i++) for (int j = j1; j < j2; j++) s += a[i][j];
        printf("%lld\n", s);
    }
    int k;
    cin >> k;
    vector<vector<ll>> b(h, vector<ll>(w, 0));
    while (k--) {
        int i1, j1, i2, j2;
        ll x;
        cin >> i1 >> j1 >> i2 >> j2 >> x;
        for (int i = i1; i < i2; i++) for (int j = j1; j < j2; j++) b[i][j] += x;
    }
    for (auto& row : b) {
        for (ll x : row) printf("%lld ", x);
        printf("\n");
    }
}
