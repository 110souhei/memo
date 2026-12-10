// 始点を全通り (start があればそれだけ) 試し、未使用の辺をたどる全探索で、全辺を使い切れるか調べる
#include <bits/stdc++.h>
using namespace std;

int n, m, directed;
vector<pair<int, int>> es;
vector<bool> used;

bool dfs(int v, int k) {
    if (k == m) return true;
    for (int i = 0; i < m; i++) {
        if (used[i]) continue;
        auto [a, b] = es[i];
        int to = -1;
        if (a == v) to = b;
        else if (!directed && b == v) to = a;
        if (to < 0) continue;
        used[i] = true;
        bool r = dfs(to, k + 1);
        used[i] = false;
        if (r) return true;
    }
    return false;
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int start;
        cin >> n >> m >> directed >> start;
        es.assign(m, {});
        for (auto& [u, v] : es) cin >> u >> v;
        used.assign(m, false);
        bool ok = m == 0;
        for (int s = 0; s < n && !ok; s++) if (start < 0 || s == start) ok = dfs(s, 0);
        printf("%d\n", ok ? 1 : 0);
    }
}
