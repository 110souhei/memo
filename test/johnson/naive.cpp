// すべてのケースに対し、Floyd‑Warshall を使い
// 端点が 0…n-1 の有向グラフに対し最短路距離行列を求める.
// 負閉路が存在すれば "-1" を出力する.
// それ以外は距離行列を出力する. たちが到達できない場合は 4e18 を使う.

#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);
    const long long INF = 4000000000000000000LL;
    int T; 
    if(!(cin >> T)) return 0;
    for (int tc = 0; tc < T; ++tc) {
        int n, m;
        cin >> n >> m;
        vector<tuple<int,int,long long>> edges;
        edges.reserve(m);
        for (int i = 0; i < m; ++i) {
            int u, v; long long w;
            cin >> u >> v >> w;
            edges.emplace_back(u,v,w);
        }

        vector<vector<long long>> dist(n, vector<long long>(n, INF));
        for (int i = 0; i < n; ++i) dist[i][i] = 0;
        for (auto &[u,v,w] : edges) {
            if (w < dist[u][v]) dist[u][v] = w;
        }
        for (int k = 0; k < n; ++k)
            for (int i = 0; i < n; ++i) if (dist[i][k] < INF)
                for (int j = 0; j < n; ++j) if (dist[k][j] < INF) {
                    long long nd = dist[i][k] + dist[k][j];
                    if (nd < dist[i][j]) dist[i][j] = nd;
                }

        bool negCycle = false;
        for (int i = 0; i < n; ++i)
            if (dist[i][i] < 0) { negCycle = true; break; }

        if (negCycle) {
            cout << "-1\n";
            continue;
        }

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                cout << dist[i][j];
                if (j + 1 == n) cout << '\n';
                else cout << ' ';
            }
        }
    }
    return 0;
}
