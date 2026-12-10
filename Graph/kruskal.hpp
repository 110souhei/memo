template <typename T>
pair<T, vector<Edge<T>>> kruskal(const Graph<T>& g) {
    int n = g.g.size();
    vector<Edge<T>> es;
    vector<bool> seen(g.es, false);
    for (auto& v : g.g) {
        for (auto& e : v) {
            if (seen[e.idx]) continue;
            seen[e.idx] = true;
            es.push_back(e);
        }
    }
    sort(es.begin(), es.end(), [](const Edge<T>& a, const Edge<T>& b) {
        return a.cost != b.cost ? a.cost < b.cost : a.idx < b.idx;
    });
    vector<int> par(n, -1);
    auto find = [&](int x) {
        int r = x;
        while (par[r] >= 0) r = par[r];
        while (par[x] >= 0) {
            int nx = par[x];
            par[x] = r;
            x = nx;
        }
        return r;
    };
    T cost = 0;
    vector<Edge<T>> used;
    for (auto& e : es) {
        int a = find(e.from), b = find(e.to);
        if (a == b) continue;
        if (par[a] > par[b]) swap(a, b);
        par[a] += par[b];
        par[b] = a;
        cost += e.cost;
        used.push_back(e);
    }
    return {cost, used};
}
