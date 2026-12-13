// これは、各クエリを O(n) で処理する単純な暴力解です。
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n, q;
        cin >> n >> q;
        vector<long long> a(n);
        for (int i = 0; i < n; ++i) cin >> a[i];
        for (int i = 0; i < q; ++i) {
            long long l, r, x;
            cin >> l >> r >> x;
            long long cnt = 0;
            for (long long j = l; j < r; ++j)
                if (a[j] == x) ++cnt;
            cout << cnt << '\n';
        }
    }
    return 0;
}
