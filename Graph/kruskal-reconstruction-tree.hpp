// Kruskalの再構成木。各頂点を葉とし、重み付き辺を増分で統合して新しいノードを作る。
// LCA(二分昇上・非再帰)でボトルネックを答える。  

struct KruskalTree {
    int n;                       // 元々の頂点数
    mutable vector<int> uf_par;          // DSU parent（0〜n-1）
    vector<int> uf_rank;
    vector<int> comp_node;       // DSU root → 再構成木ノードID
    vector<int> tree_par;        // 再構成木の親
    vector<vector<int>> child;   // 子リスト
    vector<long long> node_weight; // ノードの重み
    vector<int> depth;           // 深さ（root=0）
    vector<vector<int>> up;      // 二分昇上
    int tot;                     // 再構成木ノード総数

    explicit KruskalTree(int n_,
                         const vector<tuple<int,int,long long>>& edges) :
        n(n_), uf_par(n_), uf_rank(n_,0), comp_node(n_) {
        iota(uf_par.begin(), uf_par.end(), 0);
        for (int i=0;i<n;i++) comp_node[i]=i;
        tree_par.assign(n, -1);
        child.assign(n, {});
        node_weight.assign(n, 0);   // 葉ノードの重みは0
        tot = n;

        vector<tuple<int,int,long long>> es = edges;
        sort(es.begin(), es.end(),
             [](const auto& a, const auto& b){ return get<2>(a) < get<2>(b); });

        for (auto [u,v,w] : es) {
            int ru = find_set(u);
            int rv = find_set(v);
            if (ru==rv) continue;
            int node_u = comp_node[ru];
            int node_v = comp_node[rv];
            int cur = tot++;
            tree_par.emplace_back(-1);
            child.emplace_back();
            node_weight.push_back(w);
            child[cur].push_back(node_u);
            child[cur].push_back(node_v);
            tree_par[node_u] = cur;
            tree_par[node_v] = cur;
            // DSU union
            int new_root;
            if (uf_rank[ru] < uf_rank[rv]) {
                uf_par[ru] = rv;
                new_root = rv;
            } else if (uf_rank[ru] > uf_rank[rv]) {
                uf_par[rv] = ru;
                new_root = ru;
            } else {
                uf_par[rv] = ru;
                uf_rank[ru] ++;
                new_root = ru;
            }
            comp_node[new_root] = cur;
        }

        // depth & up table
        depth.assign(tot, -1);
        int LOG = 1;
        while ((1LL<<LOG) <= tot) LOG++;
        up.assign(LOG, vector<int>(tot, -1));
        for (int v=0; v<tot; ++v) up[0][v] = tree_par[v];
        for (int k=1; k<LOG; ++k) {
            for (int v=0; v<tot; ++v) {
                int mid = up[k-1][v];
                up[k][v] = (mid==-1 ? -1 : up[k-1][mid]);
            }
        }

        // depth via stack (non‑recursive)
        vector<int> st;
        for (int v=0; v<tot; ++v) if (tree_par[v]==-1) {
            depth[v]=0; st.push_back(v);
            while (!st.empty()) {
                int cur = st.back(); st.pop_back();
                for (int ch : child[cur]) {
                    depth[ch] = depth[cur] + 1;
                    st.push_back(ch);
                }
            }
        }
    }

    // DSU
    int find_set(int v) const {
        if (uf_par[v]==v) return v;
        return uf_par[v]=find_set(uf_par[v]);
    }

    // 接続判定
    bool connected(int u, int v) const { return find_set(u)==find_set(v); }

    // ボトルネック
    long long bottleneck(int u, int v) const {
        if (!connected(u,v)) return -1;
        int a=u, b=v;
        if (depth[a] < depth[b]) swap(a,b);
        int diff = depth[a]-depth[b];
        for (int k=0; diff; ++k, diff>>=1) {
            if (diff&1) a = up[k][a];
        }
        if (a==b) return node_weight[a];
        for (int k=int(up.size())-1; k>=0; --k) {
            if (up[k][a]!=-1 && up[k][a]!=up[k][b]) {
                a = up[k][a];
                b = up[k][b];
            }
        }
        return node_weight[up[0][a]];
    }
};
