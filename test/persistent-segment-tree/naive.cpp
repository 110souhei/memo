// 版ごとに配列を丸ごとコピーして持ち、区間は端から順に計算する
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        using F = pair<ll, ll>;
        vector<vector<F>> ver(2, vector<F>(n, F{1, 0}));
        for (auto& [x, y] : ver[1]) cin >> x >> y;
        auto comp = [](F f, F g) { return F{g.first * f.first % MOD, (g.first * f.second + g.second) % MOD}; };
        while (q--) {
            int t, v;
            cin >> t >> v;
            if (t <= 1) {
                int k;
                F x;
                cin >> k >> x.first >> x.second;
                vector<F> b = ver[v];
                b[k] = t == 0 ? x : comp(b[k], x);
                ver.push_back(b);
            } else if (t == 2) {
                int l, r;
                cin >> l >> r;
                F f{1, 0};
                for (int i = l; i < r; i++) f = comp(f, ver[v][i]);
                printf("%lld %lld\n", f.first, f.second);
            } else {
                int k;
                cin >> k;
                printf("%lld %lld\n", ver[v][k].first, ver[v][k].second);
            }
        }

        int n2, m, q2;
        cin >> n2 >> m >> q2;
        vector<vector<int>> c(1, vector<int>(m, 0));
        for (int i = 0; i < n2; i++) {
            int x;
            cin >> x;
            vector<int> b = c.back();
            b[x]++;
            c.push_back(b);
        }
        while (q2--) {
            int t;
            cin >> t;
            int l = 0, r, lo, k;
            if (t == 4) cin >> r >> lo >> k;
            else cin >> l >> r >> lo >> k;
            // [lo, e) の個数が k 以下である最大の e
            int e = lo, s = 0;
            while (e < m && s + c[r][e] - c[l][e] <= k) s += c[r][e] - c[l][e], e++;
            printf("%d\n", e);
        }
    }
}
