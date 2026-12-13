// 穴抜き法の結果を確認する単純なブルートフォース
// 単に三角形数（N-2, 0 以外は 0）、ポリゴン面積の２倍（絶対値）とフラグ 1 を出力
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int N;
        cin >> N;
        vector<pair<ll,ll>> P(N);
        for (int i = 0; i < N; ++i) {
            cin >> P[i].first >> P[i].second;
        }
        int tri = (N >= 3 ? N - 2 : 0);
        __int128 sum = 0;
        for (int i = 0; i < N; ++i) {
            int j = (i + 1) % N;
            sum += (__int128)P[i].first * P[j].second - (__int128)P[j].first * P[i].second;
        }
        ll area2 = ll(abs(sum));
        cout << tri << ' ' << area2 << " 1\n";
    }
    return 0;
}
