template <typename Cap, typename Cost>
struct MinCostFlow {
    struct E {
        int to, rev;
        Cap cap;
        Cost cost;
    };

    struct EdgeInfo {
        int from, to;
        Cap cap, flow;
        Cost cost;
    };

    int n;
    vector<vector<E>> g;
    vector<pair<int, int>> pos;
    bool has_negative = false;

    explicit MinCostFlow(int n) : n(n), g(n) {}

    int add_edge(int from, int to, Cap cap, Cost cost) {
        int m = pos.size();
        int fi = g[from].size(), ti = g[to].size();
        if (from == to) ti++;
        pos.emplace_back(from, fi);
        g[from].push_back({to, ti, cap, cost});
        g[to].push_back({from, fi, Cap(0), -cost});
        if (cost < 0) has_negative = true;
        return m;
    }

    EdgeInfo get_edge(int i) const {
        const E& e = g[pos[i].first][pos[i].second];
        const E& r = g[e.to][e.rev];
        return {pos[i].first, e.to, e.cap + r.cap, r.cap, e.cost};
    }

    vector<EdgeInfo> edges() const {
        vector<EdgeInfo> res;
        for (int i = 0; i < (int)pos.size(); i++) res.push_back(get_edge(i));
        return res;
    }

    pair<Cap, Cost> flow(int s, int t, Cap limit = numeric_limits<Cap>::max()) { return slope(s, t, limit).back(); }

    // 流量とコストの関係の折れ線の頂点 {流量, コスト}。(0, 0) から始まる
    vector<pair<Cap, Cost>> slope(int s, int t, Cap limit = numeric_limits<Cap>::max()) {
        const Cost INF_COST = numeric_limits<Cost>::max();
        vector<Cost> h(n, 0), dist(n);
        vector<int> pv(n), pe(n);
        if (has_negative) {
            vector<Cost> d(n, INF_COST);
            d[s] = 0;
            for (int it = 0; it < n; it++) {
                for (int v = 0; v < n; v++) {
                    if (d[v] == INF_COST) continue;
                    for (auto& e : g[v]) {
                        if (e.cap > 0 && d[v] + e.cost < d[e.to]) d[e.to] = d[v] + e.cost;
                    }
                }
            }
            for (int v = 0; v < n; v++) h[v] = d[v] == INF_COST ? 0 : d[v];
        }
        Cap fl = 0;
        Cost cost = 0, prev = 0;
        vector<pair<Cap, Cost>> res = {{0, 0}};
        while (fl < limit) {
            fill(dist.begin(), dist.end(), INF_COST);
            dist[s] = 0;
            priority_queue<pair<Cost, int>, vector<pair<Cost, int>>, greater<pair<Cost, int>>> q;
            q.push({0, s});
            while (!q.empty()) {
                auto [d, v] = q.top();
                q.pop();
                if (dist[v] < d) continue;
                for (int i = 0; i < (int)g[v].size(); i++) {
                    const E& e = g[v][i];
                    if (e.cap <= 0) continue;
                    Cost nd = d + e.cost + h[v] - h[e.to];
                    if (nd < dist[e.to]) {
                        dist[e.to] = nd, pv[e.to] = v, pe[e.to] = i;
                        q.push({nd, e.to});
                    }
                }
            }
            if (dist[t] == INF_COST) break;
            for (int v = 0; v < n; v++) h[v] += min(dist[v], dist[t]);
            Cap d = limit - fl;
            for (int v = t; v != s; v = pv[v]) d = min(d, g[pv[v]][pe[v]].cap);
            for (int v = t; v != s; v = pv[v]) {
                E& e = g[pv[v]][pe[v]];
                e.cap -= d;
                g[v][e.rev].cap += d;
            }
            Cost c = h[t] - h[s];
            fl += d, cost += d * c;
            if (res.size() >= 2 && prev == c) res.pop_back();
            res.push_back({fl, cost});
            prev = c;
        }
        return res;
    }
};
