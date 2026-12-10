// 愚直解: atan2 (long double) で偏角を求めて比べる。出力の形式は sol.cpp と同じ。
// 同じ向きの点が誤差で別の偏角にならないよう、方向ベクトルを gcd で約分してから atan2 に渡す
// (同じ向きなら約分後のベクトルが一致するので、偏角もビット単位で一致する)。
// 約分後の成分が小さければ (gen.cpp では 1000 以下)、違う向きの偏角の差は誤差よりずっと大きい。
// 原点は atan2(0, 0) = 0 と同じく偏角 0、負の x 軸上は atan2(+0, 負) = π。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int n;
    cin >> n;
    vector<pair<ll, ll>> ps(n);
    for (auto& [x, y] : ps) cin >> x >> y;

    vector<long double> key(n);
    for (int i = 0; i < n; i++) {
        auto [x, y] = ps[i];
        if (x == 0 && y == 0) {
            key[i] = 0;
            continue;
        }
        ll g = gcd(llabs(x), llabs(y));
        ll rx = x / g, ry = y / g;
        if (max(llabs(rx), llabs(ry)) > 1000000) {
            cerr << "naive: direction too large" << endl;
            return 1;
        }
        key[i] = atan2l((long double)ry, (long double)rx);
    }

    if (n <= 100) {
        for (int i = 0; i < n; i++) {
            string s;
            for (int j = 0; j < n; j++) s += key[i] < key[j] ? '1' : '0';
            cout << s << '\n';
        }
    }

    vector<int> idx(n);
    iota(idx.begin(), idx.end(), 0);
    stable_sort(idx.begin(), idx.end(), [&](int i, int j) { return key[i] < key[j]; });
    for (int i : idx) cout << ps[i].first << ' ' << ps[i].second << '\n';
}
