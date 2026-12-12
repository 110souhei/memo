#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// g[k][v] = 0 から v へちょうど k 本で行く最短距離 を O(N^3) の DP で求める。入力が Monge かも確かめる
int main() {
    const __int128 NONE = (__int128)1 << 100;
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        vector<vector<ll>> w(n + 1, vector<ll>(n + 1, 0));
        for (int i = 0; i < n; i++) for (int j = i + 1; j <= n; j++) cin >> w[i][j];
        for (int i = 0; i <= n; i++) for (int j = i + 2; j < n; j++) {
            if ((__int128)w[i][j] + w[i + 1][j + 1] > (__int128)w[i][j + 1] + w[i + 1][j]) puts("NOT MONGE");
        }

        vector<ll> dist(n + 1, 0);
        for (int j = 1; j <= n; j++) {
            dist[j] = w[0][j];
            for (int i = 1; i < j; i++) dist[j] = min(dist[j], dist[i] + w[i][j]);
        }
        vector<vector<__int128>> g(n + 1, vector<__int128>(n + 1, NONE));
        g[0][0] = 0;
        for (int k = 1; k <= n; k++) for (int j = 1; j <= n; j++) for (int i = 0; i < j; i++) {
            if (g[k - 1][i] != NONE) g[k][j] = min(g[k][j], g[k - 1][i] + w[i][j]);
        }
        for (ll x : dist) printf("%lld ", x);
        puts("");
        for (int v = 0; v <= n; v++) {
            int k = 0;
            while (g[k][v] != dist[v]) k++;
            printf("%d ", k);
        }
        puts("");
        for (int k = 1; k <= n; k++) printf("%lld ", (ll)g[k][n]);
        puts("");
    }
}
