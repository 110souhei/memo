// s から t への歩道の長さを短い順に K 個 (足りなければあるだけ)。重みは非負。O((N + M) log N + K log K)
template <typename T>
vector<ll> k_shortest_walk(const Graph<T>& g, int s, int t, int K) {
    int n = g.g.size();
    if (K <= 0) return {};
    // 逆向きの辺を CSR で持つ。値は {始点, g.g[始点] での番号}
    vector<int> start(n + 1);
    for (int v = 0; v < n; v++) for (auto& e : g.g[v]) start[e.to + 1]++;
    for (int v = 0; v < n; v++) start[v + 1] += start[v];
    vector<P> rev(start[n]);
    {
        vector<int> pos(start.begin(), start.end() - 1);
        for (int v = 0; v < n; v++) {
            for (int i = 0; i < (int)g.g[v].size(); i++) rev[pos[g.g[v][i].to]++] = {v, i};
        }
    }

    // t への最短路木。tree[v]: 木の辺の g.g[v] での番号 (t と t へ行けない頂点は -1)
    vector<ll> dist(n, INF);
    vector<int> tree(n, -1), order;
    vector<char> done(n);
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> dq;
    dist[t] = 0;
    dq.push({0, t});
    while (!dq.empty()) {
        int v = dq.top().second;
        dq.pop();
        if (done[v]) continue;
        done[v] = true;
        order.push_back(v);
        for (int j = start[v]; j < start[v + 1]; j++) {
            auto [u, i] = rev[j];
            ll d = dist[v] + g.g[u][i].cost;
            if (d < dist[u]) dist[u] = d, tree[u] = i, dq.push({d, u});
        }
    }
    if (!done[s]) return {};

    // 永続 leftist heap。cost: 木の辺の代わりにその辺を使うと増える長さ、to: その辺の行き先
    struct Node {
        ll cost;
        int to, l, r, rank;
    };
    vector<Node> nodes(1, {0, -1, 0, 0, 0});   // 0 は空
    vector<int> path;
    // base 以降の番号は今作っているヒープだけのものなので、コピーせずに書き換える
    auto insert = [&](int root, ll cost, int to, int base) {
        // 右の鎖を cost 未満の間だけ下り、通った頂点を付け直す
        path.clear();
        int x = root;
        while (x && nodes[x].cost < cost) path.push_back(x), x = nodes[x].r;
        int y = nodes.size();
        nodes.push_back({cost, to, x, 0, 1});
        while (!path.empty()) {
            int z = path.back();
            path.pop_back();
            if (z < base) {
                Node copied = nodes[z];
                z = nodes.size();
                nodes.push_back(copied);
            }
            Node& a = nodes[z];
            a.r = y;
            if (nodes[a.l].rank < nodes[a.r].rank) swap(a.l, a.r);
            a.rank = nodes[a.r].rank + 1;
            y = z;
        }
        return y;
    };
    // heap[v]: v から木に沿って t へ行く間に外れられる辺の全体。木の親は order で先に来る
    vector<int> heap(n);
    for (int v : order) {
        if (tree[v] >= 0) heap[v] = heap[g.g[v][tree[v]].to];
        int base = nodes.size();
        for (int i = 0; i < (int)g.g[v].size(); i++) {
            auto& e = g.g[v][i];
            if (i != tree[v] && done[e.to]) heap[v] = insert(heap[v], e.cost + dist[e.to] - dist[v], e.to, base);
        }
    }

    // {長さ, 最後に木から外れた辺} の小さい順に取り出す
    vector<ll> res = {dist[s]};
    priority_queue<pair<ll, int>, vector<pair<ll, int>>, greater<pair<ll, int>>> q;
    if (heap[s]) q.push({dist[s] + nodes[heap[s]].cost, heap[s]});
    while ((int)res.size() < K && !q.empty()) {
        auto [len, x] = q.top();
        q.pop();
        res.push_back(len);
        const Node& a = nodes[x];
        for (int c : {a.l, a.r}) if (c) q.push({len - a.cost + nodes[c].cost, c});
        int h = heap[a.to];
        if (h) q.push({len + nodes[h].cost, h});
    }
    return res;
}
