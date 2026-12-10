template <typename T>
struct DifferenceConstraints {
    int n;
    Graph<T> g;

    explicit DifferenceConstraints(int n) : n(n), g(n) {}

    // x_v - x_u <= w
    void add(int u, int v, T w) { g.add_d_edge(u, v, w); }

    // すべての制約を満たす解を 1 つ返す (各値は 0 以下)。矛盾していれば空
    vector<T> solution() const {
        vector<T> x(n, T(0));
        for (int it = 0; it < n; it++) {
            bool upd = false;
            for (int u = 0; u < n; u++) {
                for (auto& e : g.g[u]) {
                    if (x[u] + e.cost < x[e.to]) x[e.to] = x[u] + e.cost, upd = true;
                }
            }
            if (!upd) return x;
        }
        return {};
    }

    bool feasible() const { return n == 0 || !solution().empty(); }

    // x_s = 0 としたときの各 x_v の最大値。上限がなければ numeric_limits<T>::max()。矛盾していれば空
    vector<T> max_from(int s) const {
        if (!feasible()) return {};
        const T MX = numeric_limits<T>::max();
        vector<T> d(n, MX);
        d[s] = 0;
        for (int it = 0; it + 1 < n; it++) {
            bool upd = false;
            for (int u = 0; u < n; u++) {
                if (d[u] == MX) continue;
                for (auto& e : g.g[u]) {
                    if (d[u] + e.cost < d[e.to]) d[e.to] = d[u] + e.cost, upd = true;
                }
            }
            if (!upd) break;
        }
        return d;
    }
};
