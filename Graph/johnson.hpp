// 全点対最短経路 (ジョンソン法)。有向グラフで、負の辺があってもよい。
// 到達できない組は INF、負閉路があれば空の vector を返す。O(NM log N)

inline vector<vector<long long>> johnson(int n,
                                         const vector<tuple<int, int, long long>>& edges)
{
    if (n <= 0) return {};

    // ---------- 1. Bellman–Ford で potentials h ---------------------------------
    vector<long long> h(n, 0);               // potentials for each vertex
    // 仮想始点から全頂点へ重み 0 の辺を張るのと同じなので、全頂点の距離を 0 から始める
    vector<long long> dist(n, 0);

    // Relax edges n times
    for (int i = 0; i < n; ++i) {
        for (auto [u, v, w] : edges) {
            if (dist[u] + w < dist[v]) dist[v] = dist[u] + w;
        }
    }

    // Check for negative cycle
    for (auto [u, v, w] : edges) {
        if (dist[u] + w < dist[v]) return {};  // negative cycle detected
    }

    // potentials are dist[vertex]
    for (int v = 0; v < n; ++v) h[v] = dist[v];

    // ---------- 2. Build reduced cost adjacency list ----------------------------
    vector<vector<pair<int, long long>>> adjRed(n);
    for (auto [u, v, w] : edges) {
        long long wRed = w + h[u] - h[v];      // w + h[u] - h[v]  >= 0
        adjRed[u].push_back({v, wRed});
    }

    // ---------- 3. Run Dijkstra from each source --------------------------------
    vector<vector<long long>> ans(n, vector<long long>(n, INF));

    // Binary min-heap: pair<dist, vertex>
    struct HeapEntry {
        long long d;
        int v;
        bool operator<(HeapEntry const& other) const { return d > other.d; } // min-heap
    };

    for (int s = 0; s < n; ++s) {
        vector<long long> d(n, INF);
        d[s] = 0;
        priority_queue<HeapEntry> pq;
        pq.push({0, s});

        while (!pq.empty()) {
            auto cur = pq.top(); pq.pop();
            if (cur.d != d[cur.v]) continue;
            for (auto [to, wRed] : adjRed[cur.v]) {
                long long nd = cur.d + wRed;
                if (nd < d[to]) {
                    d[to] = nd;
                    pq.push({nd, to});
                }
            }
        }

        // Convert reduced distances back to original costs
        for (int t = 0; t < n; ++t) {
            if (d[t] == INF) continue;
            ans[s][t] = d[t] + h[t] - h[s];
        }
    }

    return ans;
}
