// 二部グラフの最大マッチング (Hopcroft-Karp)。左 n 頂点、右 m 頂点
struct BipartiteMatching {
    int n, m, matched = 0;
    vector<vector<int>> g;
    vector<int> ml, mr;   // ml[l]: l と組む右の頂点、mr[r]: r と組む左の頂点 (なければ -1)

    BipartiteMatching(int n, int m) : n(n), m(m), g(n), ml(n, -1), mr(m, -1) {}

    void add_edge(int l, int r) { g[l].push_back(r); }

    // 最大マッチングの大きさ。O(E √V)
    int max_matching() {
        vector<int> dist(n), it(n), st;
        while (true) {
            queue<int> q;
            for (int l = 0; l < n; l++) {
                dist[l] = ml[l] < 0 ? 0 : -1;
                if (ml[l] < 0) q.push(l);
            }
            bool found = false;
            while (!q.empty()) {
                int l = q.front();
                q.pop();
                for (int r : g[l]) {
                    int l2 = mr[r];
                    if (l2 < 0) found = true;
                    else if (dist[l2] < 0) dist[l2] = dist[l] + 1, q.push(l2);
                }
            }
            if (!found) break;
            fill(it.begin(), it.end(), 0);
            for (int s = 0; s < n; s++) {
                if (ml[s] >= 0) continue;
                // s から増加路を非再帰 DFS で探す
                st.assign(1, s);
                while (!st.empty()) {
                    int l = st.back();
                    if (it[l] == (int)g[l].size()) {
                        dist[l] = -1;
                        st.pop_back();
                        if (!st.empty()) it[st.back()]++;
                        continue;
                    }
                    int r = g[l][it[l]], l2 = mr[r];
                    if (l2 < 0) {
                        for (int a : st) {
                            int b = g[a][it[a]];
                            ml[a] = b, mr[b] = a;
                        }
                        matched++;
                        break;
                    }
                    if (dist[l2] == dist[l] + 1) st.push_back(l2);
                    else it[l]++;
                }
            }
        }
        return matched;
    }

    vector<pair<int, int>> matching() const {
        vector<pair<int, int>> res;
        for (int l = 0; l < n; l++) {
            if (ml[l] >= 0) res.emplace_back(l, ml[l]);
        }
        return res;
    }

    // 最小頂点被覆 {左の頂点, 右の頂点} (König の定理)。max_matching の後に呼ぶ
    pair<vector<int>, vector<int>> min_vertex_cover() const {
        vector<bool> vl(n, false), vr(m, false);
        queue<int> q;
        for (int l = 0; l < n; l++) {
            if (ml[l] < 0) vl[l] = true, q.push(l);
        }
        while (!q.empty()) {
            int l = q.front();
            q.pop();
            for (int r : g[l]) {
                if (vr[r] || mr[r] < 0) continue;
                vr[r] = true;
                if (!vl[mr[r]]) vl[mr[r]] = true, q.push(mr[r]);
            }
        }
        pair<vector<int>, vector<int>> res;
        for (int l = 0; l < n; l++) {
            if (!vl[l]) res.first.push_back(l);
        }
        for (int r = 0; r < m; r++) {
            if (vr[r]) res.second.push_back(r);
        }
        return res;
    }
};

// 二部グラフ g の最大マッチング。mate[v] は v と組む頂点 (なければ -1)。二部グラフでなければ空
template <typename T>
vector<int> bipartite_matching(const Graph<T>& g) {
    int n = g.g.size();
    vector<int> color(n, -1), id(n);
    int cnt[2] = {0, 0};
    for (int s = 0; s < n; s++) {
        if (color[s] >= 0) continue;
        color[s] = 0;
        vector<int> st = {s};
        while (!st.empty()) {
            int v = st.back();
            st.pop_back();
            for (auto& e : g.g[v]) {
                if (color[e.to] < 0) color[e.to] = color[v] ^ 1, st.push_back(e.to);
                else if (color[e.to] == color[v]) return {};
            }
        }
    }
    vector<int> rev[2];
    for (int v = 0; v < n; v++) id[v] = cnt[color[v]]++, rev[color[v]].push_back(v);
    BipartiteMatching bm(cnt[0], cnt[1]);
    for (int v = 0; v < n; v++) {
        if (color[v] != 0) continue;
        for (auto& e : g.g[v]) bm.add_edge(id[v], id[e.to]);
    }
    bm.max_matching();
    vector<int> mate(n, -1);
    for (auto [l, r] : bm.matching()) {
        int u = rev[0][l], v = rev[1][r];
        mate[u] = v, mate[v] = u;
    }
    return mate;
}
