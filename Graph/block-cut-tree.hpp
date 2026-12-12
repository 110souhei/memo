template <typename T>
struct BlockCutTree {
    int n;
    vector<vector<int>> comp_vertices;  // 成分ごとの頂点
    vector<vector<int>> comp_edges;     // 成分ごとの辺番号 idx
    vector<int> edge_comp;              // 辺番号 idx ごとの成分番号 (自己ループは -1)
    vector<int> articulation;           // 関節点 (昇順)
    Graph<int> tree;                    // 頂点 0..n-1 が元の頂点、n + i が成分 i

    explicit BlockCutTree(const Graph<T>& g) : n(g.g.size()), edge_comp(g.es, -1) {
        vector<int> ord(n, -1), low(n), it(n, 0), pe(n, -1), st, vs, es;
        int k = 0;
        for (int r = 0; r < n; r++) {
            if (ord[r] >= 0) continue;
            ord[r] = low[r] = k++;
            st.assign(1, r);
            while (!st.empty()) {
                int v = st.back();
                if (it[v] < (int)g.g[v].size()) {
                    const auto& e = g.g[v][it[v]++];
                    int w = e.to;
                    if (w == v || e.idx == pe[v]) continue;
                    if (ord[w] < 0) {
                        ord[w] = low[w] = k++;
                        pe[w] = e.idx;
                        st.push_back(w), vs.push_back(w), es.push_back(e.idx);
                    } else if (ord[w] < ord[v]) {
                        // 祖先への後退辺 (多重辺を含む)。子孫からの後退辺は子孫の側で積んである
                        low[v] = min(low[v], ord[w]);
                        es.push_back(e.idx);
                    }
                    continue;
                }
                st.pop_back();
                if (st.empty()) break;
                int p = st.back();
                low[p] = min(low[p], low[v]);
                if (low[v] < ord[p]) continue;
                // p が v の部分木を切り離す: v から上に積んだ頂点と p、辺 (p, v) から上に積んだ辺が 1 つの成分
                vs.push_back(p);
                auto iv = find(vs.rbegin(), vs.rend(), v).base() - 1;
                auto ie = find(es.rbegin(), es.rend(), pe[v]).base() - 1;
                for (auto i = ie; i != es.end(); i++) edge_comp[*i] = comp_edges.size();
                comp_vertices.emplace_back(iv, vs.end());
                comp_edges.emplace_back(ie, es.end());
                vs.erase(iv, vs.end());
                es.erase(ie, es.end());
            }
            // 自己ループ以外の辺を持たない頂点は 1 頂点だけの成分
            if (k == ord[r] + 1) comp_vertices.push_back({r}), comp_edges.emplace_back();
        }
        int m = comp_vertices.size();
        tree = Graph<int>(n + m);
        for (int i = 0; i < m; i++) {
            for (int v : comp_vertices[i]) tree.add_edge(v, n + i);
        }
        for (int v = 0; v < n; v++) {
            if (is_articulation(v)) articulation.push_back(v);
        }
    }

    int size() const { return comp_vertices.size(); }

    // v を取り除くと連結成分が増えるか (v を含む成分が 2 つ以上)
    bool is_articulation(int v) const { return tree.g[v].size() >= 2; }
};
