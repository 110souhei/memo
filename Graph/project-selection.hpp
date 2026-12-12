template <typename T = ll>
struct ProjectSelection {
    // 頂点 0 = s (x = 0 の側)、1 = t (x = 1 の側)、2 + i = 変数 i。その後ろに add_3 の補助の頂点
    int n, m;
    T base = 0;
    vector<T> cost0, cost1;          // 頂点ごとの x = 0 / x = 1 のときの費用 (負でもよい)
    vector<tuple<int, int, T>> es;   // (u, v, c): x_u = 0 かつ x_v = 1 なら c (>= 0)
    vector<pair<int, int>> inf_es;   // (u, v): x_u = 0 かつ x_v = 1 を禁止

    explicit ProjectSelection(int n) : n(n), m(n + 2), cost0(n + 2), cost1(n + 2) {}

    void add_const(T c) { base += c; }

    void add_1(int i, T c0, T c1) { cost0[i + 2] += c0, cost1[i + 2] += c1; }

    void add_01(int i, int j, T c) {
        assert(c >= 0);
        if (i != j && c > 0) es.emplace_back(i + 2, j + 2, c);
    }

    void add_2(int i, int j, T c00, T c01, T c10, T c11) {
        if (i == j) {
            add_1(i, c00, c11);
            return;
        }
        assert(c01 + c10 >= c00 + c11);
        base += c00;
        add_1(i, 0, c10 - c00);
        add_1(j, 0, c11 - c10);
        add_01(i, j, c01 + c10 - c00 - c11);
    }

    void add_imply(int i, int j) {
        if (i != j) inf_es.emplace_back(j + 2, i + 2);
    }

    void fix(int i, int v) {
        if (v) inf_es.emplace_back(i + 2, 1);
        else inf_es.emplace_back(0, i + 2);
    }

    // f[4 x_i + 2 x_j + x_k]
    void add_3(int i, int j, int k, const array<T, 8>& f) {
        assert(i != j && j != k && k != i);
        // f = f[0] + (1 次の項) + cij x_i x_j + cik x_i x_k + cjk x_j x_k + a x_i x_j x_k
        T a = f[7] - f[6] - f[5] - f[3] + f[4] + f[2] + f[1] - f[0];
        T cij = f[6] - f[4] - f[2] + f[0], cik = f[5] - f[4] - f[1] + f[0], cjk = f[3] - f[2] - f[1] + f[0];
        assert(max({cij, cik, cjk}) <= 0 && max({cij, cik, cjk}) + a <= 0);
        base += f[0];
        add_1(i, 0, f[4] - f[0]);
        add_1(j, 0, f[2] - f[0]);
        add_1(k, 0, f[1] - f[0]);
        T p = max(a, T(0));
        add_2(i, j, 0, 0, 0, cij + p);
        add_2(i, k, 0, 0, 0, cik + p);
        add_2(j, k, 0, 0, 0, cjk + p);
        if (a == 0) return;
        // a < 0: a x_i x_j x_k = min_w (-a) w (2 - x_i - x_j - x_k)
        // a > 0: a x_i x_j x_k = a (x_i x_j + x_i x_k + x_j x_k) + min_w a w (1 - x_i - x_j - x_k)
        int w = m - 2;
        m++, cost0.push_back(0), cost1.push_back(0);
        add_1(w, 0, a < 0 ? -2 * a : a);
        T q = a < 0 ? a : -a;
        for (int v : {i, j, k}) add_2(w, v, 0, 0, 0, q);
    }

    // {最小値, x}。制約を満たす割り当てがなければ {numeric_limits<T>::max(), {}}
    pair<T, vector<int>> solve() const {
        Dinic d(m);
        T res = base, sum = 0;
        for (int v = 2; v < m; v++) {
            T c0 = cost0[v], c1 = cost1[v];
            res += min(c0, c1);
            if (c0 > c1) d.add_edge(v, 1, c0 - c1), sum += c0 - c1;
            if (c1 > c0) d.add_edge(0, v, c1 - c0), sum += c1 - c0;
        }
        for (auto& [u, v, c] : es) d.add_edge(u, v, c), sum += c;
        // 有限の辺だけのカットは sum 以下なので、禁止の辺は sum + 1 で無限大の代わりになる
        for (auto& [u, v] : inf_es) d.add_edge(u, v, sum + 1);
        T f = d.flow(0, 1, sum + 1);
        if (f > sum) return {numeric_limits<T>::max(), {}};
        vector<bool> vis = d.reach(0);
        vector<int> x(n);
        for (int i = 0; i < n; i++) x[i] = !vis[i + 2];
        return {res + f, x};
    }

    struct Dinic {
        struct E {
            int to, rev;
            T cap;
        };
        vector<vector<E>> g;
        vector<int> level, it;

        explicit Dinic(int n) : g(n), level(n), it(n) {}

        void add_edge(int u, int v, T c) {
            g[u].push_back({v, (int)g[v].size(), c});
            g[v].push_back({u, (int)g[u].size() - 1, T(0)});
        }

        bool bfs(int s, int t) {
            fill(level.begin(), level.end(), -1);
            queue<int> q;
            level[s] = 0;
            q.push(s);
            while (!q.empty()) {
                int v = q.front();
                q.pop();
                for (auto& e : g[v]) {
                    if (e.cap > 0 && level[e.to] < 0) level[e.to] = level[v] + 1, q.push(e.to);
                }
            }
            return level[t] >= 0;
        }

        T flow(int s, int t, T lim) {
            T res = 0;
            vector<int> st;
            while (res < lim && bfs(s, t)) {
                fill(it.begin(), it.end(), 0);
                // s からの道を st に持つ非再帰 DFS。st[k] から出る辺は g[st[k]][it[st[k]]]
                st.assign(1, s);
                while (!st.empty()) {
                    int v = st.back();
                    if (v == t) {
                        T f = lim - res;
                        for (int k = 0; k + 1 < (int)st.size(); k++) f = min(f, g[st[k]][it[st[k]]].cap);
                        int back = -1;
                        for (int k = 0; k + 1 < (int)st.size(); k++) {
                            E& e = g[st[k]][it[st[k]]];
                            e.cap -= f, g[e.to][e.rev].cap += f;
                            if (back < 0 && e.cap == 0) back = k;
                        }
                        res += f;
                        if (res == lim) return res;
                        st.resize(back + 1);
                        continue;
                    }
                    int& i = it[v];
                    while (i < (int)g[v].size() && (g[v][i].cap == 0 || level[g[v][i].to] != level[v] + 1)) i++;
                    if (i < (int)g[v].size()) {
                        st.push_back(g[v][i].to);
                    } else {
                        level[v] = -1;
                        st.pop_back();
                        if (!st.empty()) it[st.back()]++;
                    }
                }
            }
            return res;
        }

        vector<bool> reach(int s) const {
            vector<bool> vis(g.size(), false);
            vector<int> st = {s};
            vis[s] = true;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (auto& e : g[v]) {
                    if (e.cap > 0 && !vis[e.to]) vis[e.to] = true, st.push_back(e.to);
                }
            }
            return vis;
        }
    };
};
