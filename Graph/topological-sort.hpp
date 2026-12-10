template <typename T>
vector<int> topological_sort(const Graph<T>& g) {
    int n = g.g.size();
    vector<int> indeg(n, 0), res;
    for (auto& es : g.g) {
        for (auto& e : es) indeg[e.to]++;
    }
    priority_queue<int, vector<int>, greater<int>> q;
    for (int v = 0; v < n; v++) {
        if (indeg[v] == 0) q.push(v);
    }
    while (!q.empty()) {
        int v = q.top();
        q.pop();
        res.push_back(v);
        for (auto& e : g.g[v]) {
            if (--indeg[e.to] == 0) q.push(e.to);
        }
    }
    if ((int)res.size() != n) return {};
    return res;
}
