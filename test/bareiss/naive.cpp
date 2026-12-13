// ブラウトフォースで行列式と階数を計算する
#include <bits/stdc++.h>
using namespace std;

long long perm_det(const vector<vector<long long>>& mat) {
    int n = mat.size();
    if (n == 0) return 1;
    vector<int> perm(n);
    iota(perm.begin(), perm.end(), 0);
    __int128 sum = 0;
    do {
        // parity
        int inv = 0;
        for (int i = 0; i < n; ++i)
            for (int j = i + 1; j < n; ++j)
                if (perm[i] > perm[j]) ++inv;
        long long sign = (inv & 1) ? -1 : 1;
        __int128 prod = 1;
        for (int i = 0; i < n; ++i) prod *= mat[i][perm[i]];
        sum += sign * prod;
    } while (next_permutation(perm.begin(), perm.end()));
    return (long long)sum;
}

int rank_of(const vector<vector<long long>>& a) {
    int n = a.size();
    if (n == 0) return 0;
    int m = a[0].size();
    if (m == 0) return 0;
    int maxk = min(n, m);
    for (int k = maxk; k >= 1; --k) {
        int rmask_limit = 1 << n;
        int cmask_limit = 1 << m;
        for (int rmask = 0; rmask < rmask_limit; ++rmask) {
            if (__builtin_popcount((unsigned)rmask) != k) continue;
            vector<int> rows;
            for (int i = 0; i < n; ++i)
                if (rmask >> i & 1) rows.push_back(i);
            for (int cmask = 0; cmask < cmask_limit; ++cmask) {
                if (__builtin_popcount((unsigned)cmask) != k) continue;
                vector<int> cols;
                for (int j = 0; j < m; ++j)
                    if (cmask >> j & 1) cols.push_back(j);
                vector<vector<long long>> sub(k, vector<long long>(k));
                for (int i = 0; i < k; ++i)
                    for (int j = 0; j < k; ++j)
                        sub[i][j] = a[rows[i]][cols[j]];
                if (perm_det(sub) != 0) return k;
            }
        }
    }
    return 0;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int op;
        cin >> op;
        if (op == 0) {
            int n; cin >> n;
            vector<vector<long long>> a(n, vector<long long>(n));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < n; ++j)
                    cin >> a[i][j];
            long long det = perm_det(a);
            cout << det << "\n";
        } else {
            int n, m; cin >> n >> m;
            vector<vector<long long>> a(n, vector<long long>(m));
            for (int i = 0; i < n; ++i)
                for (int j = 0; j < m; ++j)
                    cin >> a[i][j];
            int r = rank_of(a);
            cout << r << "\n";
        }
    }
    return 0;
}
