// 座標が小さい (|座標| <= 20) ときは 1 × 1 のマスを塗って数える
// それ以外は x, y を座標圧縮した格子の各マスについて、覆う長方形の枚数を全部の長方形を見て数える
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, k;
        cin >> n >> k;
        vector<array<ll, 4>> rs;
        bool small = true;
        for (int i = 0; i < n; i++) {
            array<ll, 4> r;
            cin >> r[0] >> r[1] >> r[2] >> r[3];
            if (r[0] >= r[2] || r[1] >= r[3]) continue;
            rs.push_back(r);
            for (ll v : r) small &= -20 <= v && v <= 20;
        }
        vector<ll> res(k + 2, 0);   // res[c]: ちょうど c 枚 (c > k はまとめて k+1)
        if (small) {
            static int c[40][40];
            memset(c, 0, sizeof(c));
            for (auto& r : rs) {
                for (ll x = r[0]; x < r[2]; x++) for (ll y = r[1]; y < r[3]; y++) c[x + 20][y + 20]++;
            }
            for (int x = 0; x < 40; x++) for (int y = 0; y < 40; y++) res[min(c[x][y], k + 1)]++;
        } else {
            vector<ll> xs, ys;
            for (auto& r : rs) xs.push_back(r[0]), xs.push_back(r[2]), ys.push_back(r[1]), ys.push_back(r[3]);
            sort(xs.begin(), xs.end());
            xs.erase(unique(xs.begin(), xs.end()), xs.end());
            sort(ys.begin(), ys.end());
            ys.erase(unique(ys.begin(), ys.end()), ys.end());
            for (int i = 0; i + 1 < (int)xs.size(); i++) for (int j = 0; j + 1 < (int)ys.size(); j++) {
                int c = 0;
                for (auto& r : rs) c += r[0] <= xs[i] && xs[i + 1] <= r[2] && r[1] <= ys[j] && ys[j + 1] <= r[3];
                res[min(c, k + 1)] += (xs[i + 1] - xs[i]) * (ys[j + 1] - ys[j]);
            }
        }
        // 1 枚以上 (和集合) と j 枚以上
        vector<ll> atleast(k + 2, 0);
        for (int j = k + 1; j >= 1; j--) atleast[j] = res[j] + (j + 1 <= k + 1 ? atleast[j + 1] : 0);
        ll uni = 0;
        for (int c = 1; c <= k + 1; c++) uni += res[c];
        printf("%lld", uni);
        for (int j = 1; j <= k; j++) printf(" %lld", atleast[j]);
        puts("");
    }
}
