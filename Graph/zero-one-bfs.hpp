template <typename T>
vector<T> zero_one_bfs(const Graph<T>& g, const vector<int>& sources) {
    const T MX = numeric_limits<T>::max();
    int n = g.g.size();
    vector<T> dist(n, MX);
    deque<int> dq;
    for (int s : sources) {
        if (dist[s] != 0) dist[s] = 0, dq.push_back(s);
    }
    while (!dq.empty()) {
        int v = dq.front();
        dq.pop_front();
        for (auto& e : g.g[v]) {
            T nd = dist[v] + e.cost;
            if (nd >= dist[e.to]) continue;
            dist[e.to] = nd;
            if (e.cost == 0) dq.push_front(e.to);
            else dq.push_back(e.to);
        }
    }
    return dist;
}

template <typename T>
vector<T> zero_one_bfs(const Graph<T>& g, int s) {
    return zero_one_bfs(g, vector<int>{s});
}
