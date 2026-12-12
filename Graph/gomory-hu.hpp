template <typename T>
struct GomoryHu {
    vector<int> par;    // 木での親 (根は頂点 0 で par[0] = -1)
    vector<T> weight;   // weight[v]: 辺 (v, par[v]) の重み = v と par[v] の最小カット

    explicit GomoryHu(const Graph<T>& g) {
        int n = g.g.size();
        par.assign(n, 0);
        weight.assign(n, T(0));
        up.assign(n, -1);
        sz.assign(n, 1);
        up_weight.assign(n, T(0));
        if (n == 0) return;

        Dinic dinic(g);
        for (int s = 1; s < n; s++) {
            int t = par[s];
            T f = dinic.flow(s, t);
            // level[v] >= 0 が最小カットの s 側
            const vector<int>& level = dinic.level;
            for (int v = 0; v < n; v++) {
                if (v != s && par[v] == t && level[v] >= 0) par[v] = s;
            }
            if (level[par[t]] >= 0) {
                // t の親も s 側なら、s を t とその親の間に入れる (根は par[0] = 0 なので当てはまらない)
                par[s] = par[t];
                par[t] = s;
                weight[s] = weight[t];
                weight[t] = f;
            } else {
                weight[s] = f;
            }
        }
        par[0] = -1;

        // 重い辺から順に、大きい方の根へ直接つなぐ。up の木の深さは O(log N)
        vector<int> ord(n - 1);
        iota(ord.begin(), ord.end(), 1);
        sort(ord.begin(), ord.end(), [&](int a, int b) { return weight[a] > weight[b]; });
        for (int v : ord) {
            int a = root(v), b = root(par[v]);
            if (sz[a] > sz[b]) swap(a, b);
            up[a] = b;
            up_weight[a] = weight[v];
            sz[b] += sz[a];
        }
    }

    // u と v (u != v) の最小カット
    T min_cut(int u, int v) const {
        T res = numeric_limits<T>::max();
        while (u != v) {
            if (sz[u] > sz[v]) swap(u, v);
            res = min(res, up_weight[u]);
            u = up[u];
        }
        return res;
    }

private:
    vector<int> up, sz;
    vector<T> up_weight;

    int root(int v) const {
        while (up[v] >= 0) v = up[v];
        return v;
    }

    struct Dinic {
        int n;
        vector<int> start, to, rev;   // 頂点 v から出る辺は [start[v], start[v + 1])
        vector<T> cap, init_cap;
        vector<int> level, iter, que, path;

        explicit Dinic(const Graph<T>& g) : n(g.g.size()), start(n + 1, 0), level(n), iter(n), que(n) {
            for (int v = 0; v < n; v++) {
                for (auto& e : g.g[v]) start[v + 1] += e.to != v;
            }
            for (int v = 0; v < n; v++) start[v + 1] += start[v];
            to.resize(start[n]);
            rev.resize(start[n]);
            init_cap.resize(start[n]);
            for (int v = 0; v < n; v++) iter[v] = start[v];
            // 無向辺は両向きとも容量 cost で、互いに逆辺になる
            for (int v = 0; v < n; v++) {
                for (auto& e : g.g[v]) {
                    if (v >= e.to) continue;
                    int a = iter[v]++, b = iter[e.to]++;
                    to[a] = e.to, rev[a] = b, init_cap[a] = e.cost;
                    to[b] = v, rev[b] = a, init_cap[b] = e.cost;
                }
            }
        }

        bool bfs(int s, int t) {
            fill(level.begin(), level.end(), -1);
            level[s] = 0;
            int head = 0, tail = 0;
            que[tail++] = s;
            while (head < tail) {
                int v = que[head++];
                for (int i = start[v]; i < start[v + 1]; i++) {
                    if (cap[i] > 0 && level[to[i]] < 0) {
                        level[to[i]] = level[v] + 1;
                        if (to[i] == t) return true;
                        que[tail++] = to[i];
                    }
                }
            }
            return false;
        }

        // 毎回、容量を元に戻してから流す
        T flow(int s, int t) {
            cap = init_cap;
            T res = 0;
            while (bfs(s, t)) {
                copy(start.begin(), start.end() - 1, iter.begin());
                path.clear();   // s から v までの辺番号
                int v = s;
                while (true) {
                    if (v == t) {
                        T f = cap[path[0]];
                        for (int i : path) f = min(f, cap[i]);
                        res += f;
                        int k = path.size();
                        for (int j = (int)path.size() - 1; j >= 0; j--) {
                            int i = path[j];
                            cap[i] -= f;
                            cap[rev[i]] += f;
                            if (cap[i] == 0) k = j;
                        }
                        // 最初に容量が尽きた辺の手前から続ける
                        v = to[rev[path[k]]];
                        path.resize(k);
                        continue;
                    }
                    int& i = iter[v];
                    while (i < start[v + 1] && !(cap[i] > 0 && level[to[i]] == level[v] + 1)) i++;
                    if (i < start[v + 1]) {
                        path.push_back(i);
                        v = to[i];
                    } else if (v == s) {
                        break;
                    } else {
                        v = to[rev[path.back()]];
                        path.pop_back();
                        iter[v]++;
                    }
                }
            }
            return res;
        }
    };
};
