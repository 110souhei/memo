template <typename T = int>
struct TreeDiameter {
    T diameter;
    vector<int> path;   // 直径の端から端までの頂点列
    vector<T> ecc;      // 各頂点からいちばん遠い頂点までの距離 (離心数)

    explicit TreeDiameter(const Graph<T>& g, int root = 0) {
        int n = g.g.size();
        vector<int> par;
        vector<T> da, db;
        auto far = [&](int s, vector<T>& d) {
            par.assign(n, -1);
            d.assign(n, T(0));
            vector<bool> vis(n, false);
            vector<int> st = {s};
            vis[s] = true;
            int best = s;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                if (d[v] > d[best]) best = v;
                for (auto& e : g.g[v]) {
                    if (vis[e.to]) continue;
                    vis[e.to] = true;
                    par[e.to] = v;
                    d[e.to] = d[v] + e.cost;
                    st.push_back(e.to);
                }
            }
            return best;
        };
        int a = far(root, da);
        int b = far(a, da);
        diameter = da[b];
        for (int v = b; v != -1; v = par[v]) path.push_back(v);
        far(b, db);
        ecc.resize(n);
        for (int v = 0; v < n; v++) ecc[v] = max(da[v], db[v]);
    }

    T radius() const {
        T r = diameter;
        for (int v : path) r = min(r, ecc[v]);
        return r;
    }

    // 離心数が最小の頂点すべて (辺のコストが正なら 1 個か 2 個)
    vector<int> center() const {
        T r = radius();
        vector<int> res;
        for (int v = 0; v < (int)ecc.size(); v++) {
            if (ecc[v] == r) res.push_back(v);
        }
        return res;
    }
};
