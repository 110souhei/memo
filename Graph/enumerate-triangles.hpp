// 無向グラフ g の三角形ごとに f(u, v, w) を 1 回ずつ呼ぶ。多重辺は 1 本にまとめ、自己ループは無視する。O(M √M)
template <typename T, typename F>
void enumerate_triangles(const Graph<T>& g, F&& f) {
    int n = g.g.size();
    // 次数の小さい方から大きい方へ向ける。出次数は O(√M)
    auto before = [&](int a, int b) {
        return make_pair(g.g[a].size(), a) < make_pair(g.g[b].size(), b);
    };
    vector<vector<int>> out(n);
    vector<int> mark(n, -1);
    for (int v = 0; v < n; v++) {
        for (auto& e : g.g[v]) {
            if (before(v, e.to) && mark[e.to] != v) mark[e.to] = v, out[v].push_back(e.to);
        }
    }
    fill(mark.begin(), mark.end(), -1);
    for (int u = 0; u < n; u++) {
        for (int v : out[u]) mark[v] = u;
        for (int v : out[u]) {
            for (int w : out[v]) {
                if (mark[w] == u) f(u, v, w);
            }
        }
    }
}

// 辺 (idx) ごとの、その辺を含む長さ 4 の閉路の個数。多重辺は別の辺として数え、自己ループは無視する。O(M √M)
template <typename T>
vector<ll> count_c4_edges(const Graph<T>& g) {
    struct E {
        int to, mul, id;   // mul: 多重度、id: まとめた辺の代表の idx
    };
    int n = g.g.size(), m = 0;
    for (auto& es : g.g) m += es.size();
    m /= 2;
    // 次数の昇順に番号を振り直す。番号順に追加するので adj[v] は to の昇順になる
    vector<int> ord(n), rk(n), root(m);
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int a, int b) { return g.g[a].size() < g.g[b].size(); });
    for (int i = 0; i < n; i++) rk[ord[i]] = i;
    vector<vector<E>> adj(n);
    for (int i = 0; i < n; i++) {
        for (auto& e : g.g[ord[i]]) {
            auto& a = adj[rk[e.to]];
            if (rk[e.to] == i) {
                root[e.idx] = e.idx;
                continue;
            }
            // g.g[v] は idx の昇順なので、最初に見た idx は両端で一致する
            if (a.empty() || a.back().to != i) a.push_back({i, 0, e.idx});
            a.back().mul++;
            root[e.idx] = a.back().id;
        }
    }
    vector<ll> res(m), cnt(n);
    for (int v = 0; v < n; v++) {
        // v が番号最大の閉路 v-u-w-u'-v を数える。cnt[w]: 長さ 2 の道 v-u-w の本数
        auto each = [&](auto&& f) {
            for (auto& a : adj[v]) {
                if (a.to > v) break;
                for (auto& b : adj[a.to]) {
                    if (b.to >= v) break;
                    f(a, b);
                }
            }
        };
        each([&](const E& a, const E& b) { cnt[b.to] += (ll)a.mul * b.mul; });
        each([&](const E& a, const E& b) {
            ll c = cnt[b.to] - (ll)a.mul * b.mul;   // u 以外を通って w から v へ戻る道
            res[a.id] += c * b.mul;
            res[b.id] += c * a.mul;
        });
        each([&](const E&, const E& b) { cnt[b.to] = 0; });
    }
    for (int i = 0; i < m; i++) res[i] = res[root[i]];
    return res;
}

// 長さ 4 の閉路の個数。多重辺と自己ループの扱いは count_c4_edges と同じ。O(M √M)
template <typename T>
ll count_c4(const Graph<T>& g) {
    __int128 s = 0;
    for (ll x : count_c4_edges(g)) s += x;
    return s / 4;
}
