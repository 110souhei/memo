// 根以外の各頂点に入る辺の選び方を全部試し、根から全頂点に行けるもののコストの和の最小値
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m, r;
        cin >> n >> m >> r;
        vector<vector<pair<int, long long>>> in(n);
        for (int i = 0; i < m; i++) {
            int u, v;
            long long c;
            cin >> u >> v >> c;
            in[v].emplace_back(u, c);
        }
        bool found = false;
        long long best = 0;
        vector<int> par(n, -1);
        auto dfs = [&](auto& self, int v, long long sum) -> void {
            if (v == n) {
                for (int s = 0; s < n; s++) {
                    int x = s;
                    for (int k = 0; k < n && x != r; k++) x = par[x];
                    if (x != r) return;
                }
                if (!found || sum < best) best = sum;
                found = true;
                return;
            }
            if (v == r) return self(self, v + 1, sum);
            for (auto [u, c] : in[v]) {
                par[v] = u;
                self(self, v + 1, sum + c);
            }
        };
        dfs(dfs, 0, 0);
        if (found) printf("%lld\n", best);
        else puts("none");
    }
}
