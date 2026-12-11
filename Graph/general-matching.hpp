// 一般グラフ g (無向) の最大マッチング (Edmonds の花アルゴリズム)。mate[v] は v と組む頂点 (なければ -1)。O(V^3 + VE)
template <typename T>
vector<int> general_matching(const Graph<T>& g) {
    int n = g.g.size();
    vector<int> mate(n, -1), par(n, -1), base(n), q(n), mark(n, 0), blossom(n, 0), vis;
    vector<char> used(n, 0);
    iota(base.begin(), base.end(), 0);
    int stamp = 0;
    // 貪欲に初期マッチングを作る
    for (int v = 0; v < n; v++) {
        if (mate[v] >= 0) continue;
        for (auto& e : g.g[v]) {
            if (e.to != v && mate[e.to] < 0) {
                mate[v] = e.to, mate[e.to] = v;
                break;
            }
        }
    }
    // 交互木の上で a, b の花の根の LCA
    auto lca = [&](int a, int b) {
        stamp++;
        while (true) {
            a = base[a];
            mark[a] = stamp;
            if (mate[a] < 0) break;
            a = par[mate[a]];
        }
        while (true) {
            b = base[b];
            if (mark[b] == stamp) return b;
            b = par[mate[b]];
        }
    };
    // v から花の根 b までの花に印を付け、花の中を逆向きにたどれるよう par を張る
    auto mark_path = [&](int v, int b, int ch) {
        while (base[v] != b) {
            blossom[base[v]] = blossom[base[mate[v]]] = stamp;
            par[v] = ch;
            ch = mate[v];
            v = par[mate[v]];
        }
    };
    // 一度増加路が見つからなかった頂点からは、あとでも見つからない
    for (int root = 0; root < n; root++) {
        if (mate[root] >= 0) continue;
        int qh = 0, qt = 0, found = -1;
        vis.assign(1, root);   // 交互木に入った頂点
        used[root] = 1, q[qt++] = root;
        while (qh < qt && found < 0) {
            int v = q[qh++];
            for (auto& e : g.g[v]) {
                int to = e.to;
                if (base[v] == base[to] || mate[v] == to) continue;
                if (to == root || (mate[to] >= 0 && par[mate[to]] >= 0)) {
                    // 偶の頂点どうしが繋がった: 奇閉路 (花) を縮める
                    int b = lca(v, to);
                    mark_path(v, b, to);
                    mark_path(to, b, v);
                    for (int i : vis) {
                        if (blossom[base[i]] != stamp) continue;
                        base[i] = b;
                        if (!used[i]) used[i] = 1, q[qt++] = i;
                    }
                } else if (par[to] < 0) {
                    par[to] = v, vis.push_back(to);
                    if (mate[to] < 0) {
                        found = to;
                        break;
                    }
                    used[mate[to]] = 1, q[qt++] = mate[to], vis.push_back(mate[to]);
                }
            }
        }
        // 増加路に沿ってマッチングを入れ替える
        for (int v = found; v >= 0;) {
            int pv = par[v], nv = mate[pv];
            mate[v] = pv, mate[pv] = v;
            v = nv;
        }
        for (int i : vis) used[i] = 0, par[i] = -1, base[i] = i;
    }
    return mate;
}
