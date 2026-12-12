template <typename T>
pair<common_type_t<T, ll>, vector<Edge<T>>> directed_mst(const Graph<T>& g, int root) {
    using S = common_type_t<T, ll>;
    // 辺ごとのヒープのノード (skew heap)。key は from から入る辺の縮約後のコスト
    struct Node {
        S key, lazy;
        int l, r;
    };
    int n = g.g.size();
    vector<Edge<T>> es;
    for (auto& v : g.g) {
        for (auto& e : v) {
            if (e.from != e.to && e.to != root) es.push_back(e);
        }
    }
    vector<Node> nd(es.size());
    auto push = [&](int x) {
        for (int c : {nd[x].l, nd[x].r}) {
            if (c >= 0) nd[c].key += nd[x].lazy, nd[c].lazy += nd[x].lazy;
        }
        nd[x].lazy = 0;
    };
    auto meld = [&](int a, int b) {
        int res = -1, *p = &res;
        while (a >= 0 && b >= 0) {
            if (nd[b].key < nd[a].key) swap(a, b);
            push(a);
            swap(nd[a].l, nd[a].r);
            *p = a;
            p = &nd[a].l;
            a = *p;
        }
        *p = a >= 0 ? a : b;
        return res;
    };

    // 頂点 n 以降は縮約でできた頂点。par は縮約の木の親、uf は今の一番外側の頂点を探す用
    vector<int> heap(2 * n, -1), par(2 * n, -1), uf(2 * n), in(2 * n, -1), state(2 * n, 0);
    iota(uf.begin(), uf.end(), 0);
    auto find = [&](int x) {
        while (uf[x] != x) x = uf[x] = uf[uf[x]];
        return x;
    };
    rep(i, (int)es.size()) {
        nd[i] = {(S)es[i].cost, 0, -1, -1};
        heap[es[i].to] = meld(heap[es[i].to], i);
    }

    // 最小の入る辺を逆にたどる。state は 0: 未処理、1: 今のパスの上、2: 根までつながった
    int cnt = n;
    state[root] = 2;
    vector<int> path;
    rep(s, n) {
        if (state[s] != 0) continue;
        path.assign(1, s);
        state[s] = 1;
        while (true) {
            int v = path.back(), h = heap[v];
            while (h >= 0 && find(es[h].from) == v) {
                push(h);
                h = meld(nd[h].l, nd[h].r);
            }
            if (h < 0) return {0, {}};
            in[v] = h;
            S w = nd[h].key;
            push(h);
            heap[v] = h = meld(nd[h].l, nd[h].r);
            if (h >= 0) nd[h].key -= w, nd[h].lazy -= w;
            int u = find(es[in[v]].from);
            if (state[u] == 2) break;
            if (state[u] == 0) {
                state[u] = 1;
                path.push_back(u);
                continue;
            }
            // u から v までのパスが閉路になったので 1 頂点に縮約する
            int c = cnt++;
            for (int x = -1; x != u;) {
                x = path.back();
                path.pop_back();
                par[x] = uf[x] = c;
                heap[c] = meld(heap[c], heap[x]);
            }
            state[c] = 1;
            path.push_back(c);
        }
        for (int v : path) state[v] = 2;
    }

    // 外側の頂点から順に、入る辺の行き先の頂点までの閉路を開く
    S cost = 0;
    vector<Edge<T>> res(n);
    res[root] = Edge<T>(-1, root, 0, -1);
    vector<bool> done(cnt, false);
    done[root] = true;
    for (int v = cnt - 1; v >= 0; v--) {
        if (done[v]) continue;
        auto& e = es[in[v]];
        cost += e.cost;
        res[e.to] = e;
        for (int x = e.to; x != v; x = par[x]) done[x] = true;
    }
    return {cost, res};
}
