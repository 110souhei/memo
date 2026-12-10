struct TwoSat {
    int n;
    vector<vector<int>> g;   // 頂点 2i: x_i = true, 2i + 1: x_i = false
    vector<bool> ans;

    explicit TwoSat(int n) : n(n), g(2 * n) {}

    // (x_i == f) または (x_j == h)
    void add_clause(int i, bool f, int j, bool h) {
        int a = 2 * i + (f ? 0 : 1), b = 2 * j + (h ? 0 : 1);
        g[a ^ 1].push_back(b);
        g[b ^ 1].push_back(a);
    }

    bool satisfiable() {
        int N = 2 * n, k = 0, cc = 0;
        vector<int> ord(N, -1), low(N, 0), comp(N, -1), it(N, 0), st, cs;
        vector<bool> on(N, false);
        for (int s = 0; s < N; s++) {
            if (ord[s] >= 0) continue;
            ord[s] = low[s] = k++;
            st.push_back(s), on[s] = true, cs.push_back(s);
            while (!cs.empty()) {
                int v = cs.back();
                if (it[v] < (int)g[v].size()) {
                    int to = g[v][it[v]++];
                    if (ord[to] < 0) {
                        ord[to] = low[to] = k++;
                        st.push_back(to), on[to] = true, cs.push_back(to);
                    } else if (on[to]) {
                        low[v] = min(low[v], ord[to]);
                    }
                } else {
                    cs.pop_back();
                    if (low[v] == ord[v]) {
                        while (true) {
                            int w = st.back();
                            st.pop_back();
                            on[w] = false, comp[w] = cc;
                            if (w == v) break;
                        }
                        cc++;
                    }
                    if (!cs.empty()) low[cs.back()] = min(low[cs.back()], low[v]);
                }
            }
        }
        ans.assign(n, false);
        for (int i = 0; i < n; i++) {
            if (comp[2 * i] == comp[2 * i + 1]) return false;
            ans[i] = comp[2 * i] < comp[2 * i + 1];
        }
        return true;
    }

    // satisfiable() が true のあとに呼ぶ
    vector<bool> answer() const { return ans; }
};
