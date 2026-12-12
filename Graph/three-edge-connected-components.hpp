template <typename T = int>
struct ThreeEdgeConnectedComponents {
    vector<int> comp;
    vector<vector<int>> groups;

    ThreeEdgeConnectedComponents() = default;

    explicit ThreeEdgeConnectedComponents(const Graph<T>& g) { build(g); }

    void build(const Graph<T>& g) {
        int n = g.g.size();
        // 頂点 v は、吸収した頂点をまとめた「v の塊」も表す
        // out: 部分木を抜けた時刻, low: 塊から後退辺で届く最小の ord, cnt: 塊から真の祖先への後退辺の本数
        // nxt: 塊 v から low[v] へ向かうパスの次の塊 (なければ -1), top: 吸収された先の頂点 (なければ -1)
        vector<int> ord(n, -1), out(n), low(n), cnt(n, 0), nxt(n, -1), top(n, -1), it(n, 0), pe(n, -1), pre, st;
        pre.reserve(n);
        // v の先のパスの先頭の塊を v に吸収する
        auto absorb = [&](int v) {
            int w = nxt[v];
            top[w] = v;
            cnt[v] += cnt[w];
            nxt[v] = nxt[w];
        };
        for (int r = 0; r < n; r++) {
            if (ord[r] >= 0) continue;
            ord[r] = low[r] = pre.size();
            pre.push_back(r);
            st.assign(1, r);
            while (!st.empty()) {
                int v = st.back();
                if (it[v] < (int)g.g[v].size()) {
                    const auto& e = g.g[v][it[v]++];
                    int w = e.to;
                    if (w == v || e.idx == pe[v]) continue;
                    if (ord[w] < 0) {
                        ord[w] = low[w] = pre.size();
                        pe[w] = e.idx;
                        pre.push_back(w);
                        st.push_back(w);
                    } else if (ord[w] < ord[v]) {
                        // 祖先への後退辺
                        cnt[v]++;
                        if (ord[w] < low[v]) {
                            low[v] = ord[w];
                            while (nxt[v] >= 0) absorb(v);
                        }
                    } else {
                        // 子孫 w からの後退辺。パスのうち w の祖先までを吸収する
                        cnt[v]--;
                        while (nxt[v] >= 0 && ord[nxt[v]] <= ord[w] && ord[w] < out[nxt[v]]) absorb(v);
                    }
                    continue;
                }
                st.pop_back();
                out[v] = pre.size();
                if (st.empty()) break;
                int p = st.back(), u = v;
                // u: p につながるパスの先頭。塊 v から出る辺が 2 本以下なら、v は 1 つの成分として確定する
                if (nxt[v] < 0 && cnt[v] <= 1) {
                    cnt[p] += cnt[v];
                    u = -1;
                } else if (cnt[v] == 0) {
                    u = nxt[v];
                }
                if (low[v] < low[p]) {
                    low[p] = low[v];
                    swap(nxt[p], u);
                }
                // low の大きい方のパスを p に吸収する
                while (u >= 0) {
                    top[u] = p;
                    cnt[p] += cnt[u];
                    u = nxt[u];
                }
            }
        }
        // top は DFS 木の祖先なので、訪問順に見れば成分の代表が決まる
        for (int v : pre) top[v] = top[v] < 0 ? v : top[top[v]];
        comp.assign(n, -1);
        groups.clear();
        for (int v = 0; v < n; v++) {
            int& c = comp[top[v]];
            if (c < 0) c = groups.size(), groups.emplace_back();
            comp[v] = c;
            groups[c].push_back(v);
        }
    }

    int size() const { return groups.size(); }

    int operator[](int v) const { return comp[v]; }

    bool same(int u, int v) const { return comp[u] == comp[v]; }
};
