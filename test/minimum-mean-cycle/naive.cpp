// 直列的 DFS で全ての単純閉路を列挙し、平均重みの最小値を算出する
#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    int T;
    if (!(cin >> T)) return 0;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<vector<pair<int, long long>>> adj(n);
        for (int i = 0; i < m; i++) {
            int u, v; long long w;
            cin >> u >> v >> w;
            adj[u].push_back({v, w});
        }

        bool found = false;
        long long bestNum = 0, bestDen = 1; // bestNum / bestDen is minimal

        vector<char> vis(n, 0);

        // DFS from each start vertex
        for (int s = 0; s < n; ++s) {
            function<void(int, long long, int)> dfs = [&](int u, long long sum, int len) {
                for (auto [v, w] : adj[u]) {
                    if (v == s) {
                        long long cycleSum = sum + w;
                        int cycleLen = len + 1;
                        if (!found || cycleSum * bestDen < bestNum * cycleLen) {
                            found = true;
                            bestNum = cycleSum;
                            bestDen = cycleLen;
                        }
                    } else if (!vis[v] && len + 1 < n) {
                        vis[v] = 1;
                        dfs(v, sum + w, len + 1);
                        vis[v] = 0;
                    }
                }
            };
            vis[s] = 1;
            dfs(s, 0, 0);
            vis[s] = 0;
        }

        if (!found) {
            cout << "0 0\n";
            continue;
        }
        // Reduce fraction
        long long g = std::gcd(std::llabs(bestNum), bestDen);
        bestNum /= g;
        bestDen /= g;
        cout << bestNum << ' ' << bestDen << "\n";
    }
    return 0;
}
