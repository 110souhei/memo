// すべてのクエリに対し、必要に応じて直接列挙または再帰で Stirling 数と Bell 数を計算して答えを出力する
#include <bits/stdc++.h>
using namespace std;
using ll = long long;

void count_cycles_perm(const vector<int>& perm, int& cycles) {
    int n = perm.size();
    vector<char> used(n, 0);
    cycles = 0;
    for (int i = 0; i < n; ++i)
        if (!used[i]) {
            ++cycles;
            int j = i;
            while (!used[j]) {
                used[j] = 1;
                j = perm[j];
            }
        }
}

void dfs_rgs(int pos, int max_val, int n, vector<int>& a,
             vector<ll>& row) {
    if (pos == n) {
        int blocks = max_val + 1;
        if (blocks <= n) row[blocks] += 1;
        return;
    }
    for (int v = 0; v <= max_val + 1; ++v) {
        a[pos] = v;
        dfs_rgs(pos + 1, max(max_val, v), n, a, row);
    }
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<vector<ll>> c(n + 1, vector<ll>(n + 1, 0));
        vector<vector<ll>> s(n + 1, vector<ll>(n + 1, 0));
        vector<ll> bell(n + 1, 0);
        // base case n = 0
        c[0][0] = 1;
        s[0][0] = 1;
        bell[0] = 1;
        // enumerate for i = 1..n
        for (int i = 1; i <= n; ++i) {
            // Stirling first kind by permutations
            vector<int> perm(i);
            iota(perm.begin(), perm.end(), 0);
            int cycles = 0;
            do {
                count_cycles_perm(perm, cycles);
                if (cycles <= i) c[i][cycles] += 1;
            } while (next_permutation(perm.begin(), perm.end()));
            // Stirling second kind by RGS
            vector<int> a(i, 0);
            a[0] = 0;
            vector<ll> row(i + 1, 0);
            dfs_rgs(1, 0, i, a, row);
            for (int k = 0; k <= i; ++k) s[i][k] = row[k];
            // Bell number
            ll sum = 0;
            for (int k = 0; k <= i; ++k) sum += s[i][k];
            bell[i] = sum;
        }
        // answer queries
        for (int qi = 0; qi < q; ++qi) {
            int t, ii, k;
            cin >> t >> ii >> k;
            ll ans = 0;
            if (t == 1) ans = c[ii][k];
            else if (t == 2) ans = s[ii][k];
            else ans = bell[ii];
            cout << ans << '\n';
        }
    }
    return 0;
}
