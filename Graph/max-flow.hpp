template <typename Cap>
struct MaxFlow {
    struct E {
        int to, rev;
        Cap cap;
    };

    struct EdgeInfo {
        int from, to;
        Cap cap, flow;
    };

    int n;
    vector<vector<E>> g;
    vector<pair<int, int>> pos;
    vector<int> level, iter;

    explicit MaxFlow(int n) : n(n), g(n), level(n), iter(n) {}

    // G の各辺を容量 cost の有向辺として張る (add_edge の無向辺は両向きになる)
    template <typename T>
    explicit MaxFlow(const Graph<T>& G) : MaxFlow(G.g.size()) {
        for (auto& es : G.g) {
            for (auto& e : es) add_edge(e.from, e.to, Cap(e.cost));
        }
    }

    // 辺番号を返す
    int add_edge(int from, int to, Cap cap) {
        int m = pos.size();
        int fi = g[from].size(), ti = g[to].size();
        if (from == to) ti++;
        pos.emplace_back(from, fi);
        g[from].push_back({to, ti, cap});
        g[to].push_back({from, fi, Cap(0)});
        return m;
    }

    EdgeInfo get_edge(int i) const {
        const E& e = g[pos[i].first][pos[i].second];
        const E& r = g[e.to][e.rev];
        return {pos[i].first, e.to, e.cap + r.cap, r.cap};
    }

    vector<EdgeInfo> edges() const {
        vector<EdgeInfo> res;
        for (int i = 0; i < (int)pos.size(); i++) res.push_back(get_edge(i));
        return res;
    }

    Cap flow(int s, int t) { return flow(s, t, numeric_limits<Cap>::max()); }

    Cap flow(int s, int t, Cap limit) {
        Cap res = 0;
        while (res < limit) {
            bfs(s, t);
            if (level[t] < 0) break;
            fill(iter.begin(), iter.end(), 0);
            Cap f = dfs(s, t, limit - res);
            if (f == 0) break;
            res += f;
        }
        return res;
    }

    // 直前の flow のあと、残余グラフで s から到達できる頂点が true
    vector<bool> min_cut(int s) const {
        vector<bool> vis(n, false);
        vector<int> st = {s};
        vis[s] = true;
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (const E& e : g[v]) {
                if (e.cap > 0 && !vis[e.to]) {
                    vis[e.to] = true;
                    st.push_back(e.to);
                }
            }
        }
        return vis;
    }

private:
    void bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        queue<int> q;
        q.push(s);
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            for (const E& e : g[v]) {
                if (e.cap > 0 && level[e.to] < 0) {
                    level[e.to] = level[v] + 1;
                    if (e.to == t) return;
                    q.push(e.to);
                }
            }
        }
    }

    Cap dfs(int v, int t, Cap f) {
        if (v == t) return f;
        Cap res = 0;
        for (int& i = iter[v]; i < (int)g[v].size(); i++) {
            E& e = g[v][i];
            if (e.cap > 0 && level[v] < level[e.to]) {
                Cap d = dfs(e.to, t, min(f - res, e.cap));
                if (d > 0) {
                    e.cap -= d;
                    g[e.to][e.rev].cap += d;
                    res += d;
                    if (res == f) return res;
                }
            }
        }
        return res;
    }
};
