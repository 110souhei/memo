// 辺 i の 2 端点が同じ強連結成分に入る最初の時刻 (辺 0..t を足した時点が t。入らなければ es.size())
vector<int> incremental_scc(int n, const vector<pair<int, int>>& es) {
    int m = es.size();
    vector<int> res(m, m), uf(n, -1), id(m), loc(n, -1), eu(m), ev(m);
    iota(id.begin(), id.end(), 0);
    auto find = [&](int v) {
        while (uf[v] >= 0) {
            if (uf[uf[v]] >= 0) uf[v] = uf[uf[v]];
            v = uf[v];
        }
        return v;
    };
    auto unite = [&](int a, int b) {
        a = find(a), b = find(b);
        if (a == b) return;
        if (uf[a] > uf[b]) swap(a, b);
        uf[a] += uf[b];
        uf[b] = a;
    };
    // 局所グラフ (CSR) と非再帰 Tarjan 法の作業用
    vector<int> vs, head, adj, ord, low, it, comp, st, cs;
    // id[lo, hi) は答えが [l, r) にある辺ちょうど。uf は答えが l 未満の辺をすべて併合した状態
    auto rec = [&](auto&& self, int l, int r, int lo, int hi) -> void {
        if (lo == hi) return;
        if (r - l == 1) {
            for (int k = lo; k < hi; k++) {
                res[id[k]] = l;
                if (l < m) unite(es[id[k]].first, es[id[k]].second);
            }
            return;
        }
        int mid = (l + r) / 2;
        // 番号 mid 未満の辺だけで、縮約したグラフの SCC を求める
        // (答えが l 未満の辺は縮約済み、r 以上の辺は時刻 mid - 1 で閉路に乗らないので要らない)
        vs.clear();
        int e_cnt = 0;
        for (int k = lo; k < hi; k++) {
            int e = id[k];
            if (e >= mid) continue;
            int a = find(es[e].first), b = find(es[e].second);
            if (loc[a] < 0) loc[a] = vs.size(), vs.push_back(a);
            if (loc[b] < 0) loc[b] = vs.size(), vs.push_back(b);
            eu[e] = loc[a], ev[e] = loc[b];
            e_cnt++;
        }
        int K = vs.size();
        head.assign(K + 1, 0);
        adj.resize(e_cnt);
        for (int k = lo; k < hi; k++) if (id[k] < mid) head[eu[id[k]] + 1]++;
        for (int v = 0; v < K; v++) head[v + 1] += head[v];
        it.assign(head.begin(), head.end() - 1);
        for (int k = lo; k < hi; k++) if (id[k] < mid) adj[it[eu[id[k]]]++] = ev[id[k]];
        it.assign(head.begin(), head.end() - 1);
        ord.assign(K, -1);
        low.resize(K);
        comp.assign(K, -1);
        int now = 0, c = 0;
        for (int s = 0; s < K; s++) {
            if (ord[s] != -1) continue;
            ord[s] = low[s] = now++;
            st.push_back(s);
            cs.push_back(s);
            while (!cs.empty()) {
                int v = cs.back();
                if (it[v] < head[v + 1]) {
                    int to = adj[it[v]++];
                    if (ord[to] == -1) {
                        ord[to] = low[to] = now++;
                        st.push_back(to);
                        cs.push_back(to);
                    } else if (comp[to] == -1) {
                        low[v] = min(low[v], ord[to]);
                    }
                    continue;
                }
                cs.pop_back();
                if (!cs.empty()) low[cs.back()] = min(low[cs.back()], low[v]);
                if (low[v] == ord[v]) {
                    while (true) {
                        int u = st.back();
                        st.pop_back();
                        comp[u] = c;
                        if (u == v) break;
                    }
                    c++;
                }
            }
        }
        for (int v : vs) loc[v] = -1;
        // 時刻 mid - 1 で同じ成分なら答えは mid 未満
        int k = partition(id.begin() + lo, id.begin() + hi, [&](int e) {
            return e < mid && comp[eu[e]] == comp[ev[e]];
        }) - id.begin();
        self(self, l, mid, lo, k);
        self(self, mid, r, k, hi);
    };
    rec(rec, 0, m + 1, 0, m);
    return res;
}

// add_d_edge で作ったグラフ版。辺の番号 idx の順に足す
template <typename T>
vector<int> incremental_scc(const Graph<T>& g) {
    vector<pair<int, int>> es;
    for (auto& v : g.g) {
        for (auto& e : v) {
            if (e.idx >= (int)es.size()) es.resize(e.idx + 1);
            es[e.idx] = {e.from, e.to};
        }
    }
    return incremental_scc(g.g.size(), es);
}
