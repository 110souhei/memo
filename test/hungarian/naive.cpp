// 各行に割り当てる列を、使った列の集合を持ちながら全探索する (m^n 通り以下)
#include <bits/stdc++.h>
using namespace std;

int n, m;
vector<vector<long long>> a;
long long best;

void dfs(int i, int used, long long sum) {
    if (i == n) {
        best = min(best, sum);
        return;
    }
    for (int j = 0; j < m; j++) {
        if (used >> j & 1) continue;
        dfs(i + 1, used | 1 << j, sum + a[i][j]);
    }
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        cin >> n >> m;
        a.assign(n, vector<long long>(m));
        for (auto& r : a) for (auto& x : r) cin >> x;
        best = LLONG_MAX;
        dfs(0, 0, 0);
        printf("%lld\n", best);
    }
}
