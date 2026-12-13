// ブルートフォースで行列積を計算する
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long MOD = 998244353LL;

    int T;
    if (!(cin >> T)) return 0;

    for (int tc = 0; tc < T; ++tc) {
        cout << '\n'; // 入力と同じフォーマットで空行を出力

        int n, m, k, cutoff;
        cin >> n >> m >> k >> cutoff;

        vector<vector<long long>> A(n, vector<long long>(m));
        for (int i = 0; i < n; ++i)
            for (int j = 0; j < m; ++j) {
                long long v;
                cin >> v;
                A[i][j] = v % MOD;
            }

        vector<vector<long long>> B(m, vector<long long>(k));
        for (int i = 0; i < m; ++i)
            for (int j = 0; j < k; ++j) {
                long long v;
                cin >> v;
                B[i][j] = v % MOD;
            }

        vector<vector<long long>> C(n, vector<long long>(k, 0));
        for (int i = 0; i < n; ++i)
            for (int p = 0; p < m; ++p)
                if (A[i][p])
                    for (int j = 0; j < k; ++j)
                        C[i][j] = (C[i][j] + A[i][p] * B[p][j]) % MOD;

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < k; ++j) {
                if (j) cout << ' ';
                cout << C[i][j];
            }
            cout << '\n';
        }
    }
    return 0;
}
