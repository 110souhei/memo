// 無向グラフの最小シュタイナー木 (Dreyfus-Wagner)
template <typename T>
struct SteinerTree {
    static constexpr T MAX = numeric_limits<T>::max() / 2;   // つなげないときの値
    int n, k;
    vector<int> ts;
    vector<vector<T>> dp;   // dp[S][v]: ターミナルの集合 S と頂点 v をつなぐ最小の重み

    SteinerTree(const Graph<T>& g, const vector<int>& terminals)
        : n(g.g.size()), k(terminals.size()), ts(terminals), dp(1 << k, vector<T>(n, MAX)), pre(1 << k, vector<int>(n, -1)), head(n + 1) {
        for (int v = 0; v < n; v++) {
            es.insert(es.end(), g.g[v].begin(), g.g[v].end());
            head[v + 1] = es.size();
        }
        fill(dp[0].begin(), dp[0].end(), T(0));
        for (int s = 1; s < 1 << k; s++) {
            int low = s & -s, rest = s ^ low;
            if (rest == 0) {
                dp[s][ts[__builtin_ctz(s)]] = 0;
            } else {
                // v で 2 つの木をつなぐ。low を含む側を a とする
                for (int x = (rest - 1) & rest;; x = (x - 1) & rest) {
                    merge(s, x | low);
                    if (x == 0) break;
                }
            }
            dijkstra(s);
        }
    }

    // ターミナルの集合 s をつなぐ最小の重み
    T cost(int s) const { return s == 0 ? T(0) : dp[s][ts[__builtin_ctz(s)]]; }
    T cost() const { return cost((1 << k) - 1); }

    // dp[s][v] を達成する木の辺。つなげないときは空
    vector<Edge<T>> tree(int s, int v) const {
        vector<Edge<T>> res;
        if (!(dp[s][v] < MAX)) return res;
        vector<bool> used(n, false);
        used[v] = true;
        vector<pair<int, int>> st = {{s, v}};
        while (!st.empty()) {
            auto [a, u] = st.back();
            st.pop_back();
            while (pre[a][u] >= 0) {
                const Edge<T>& e = es[pre[a][u]];
                u = e.from;
                // 重み 0 の辺があると、もう木にある頂点に戻ってくることがある。その辺は要らない
                if (!used[u]) used[u] = true, res.push_back(e);
            }
            if (pre[a][u] == -1) continue;
            int b = ~pre[a][u];
            st.emplace_back(b, u);
            st.emplace_back(a ^ b, u);
        }
        return res;
    }
    vector<Edge<T>> tree(int s) const { return s == 0 ? vector<Edge<T>>() : tree(s, ts[__builtin_ctz(s)]); }
    vector<Edge<T>> tree() const { return tree((1 << k) - 1); }

private:
    vector<vector<int>> pre;   // 0 以上: 最後に使った辺 (es の添字)、-1: なし、それ以外: ~(分けた片方の集合)
    vector<int> head;
    vector<Edge<T>> es;

    void merge(int s, int a) {
        const T *x = dp[a].data(), *y = dp[s ^ a].data();
        T* d = dp[s].data();
        int* p = pre[s].data();
        for (int v = 0; v < n; v++) {
            T c = x[v] + y[v];
            if (c < d[v]) d[v] = c, p[v] = ~a;
        }
    }

    void dijkstra(int s) {
        vector<T>& d = dp[s];
        vector<pair<T, int>> init;
        for (int v = 0; v < n; v++) {
            if (d[v] < MAX) init.emplace_back(d[v], v);
        }
        priority_queue<pair<T, int>, vector<pair<T, int>>, greater<pair<T, int>>> q(greater<pair<T, int>>(), move(init));
        while (!q.empty()) {
            auto [c, v] = q.top();
            q.pop();
            if (d[v] < c) continue;
            for (int i = head[v]; i < head[v + 1]; i++) {
                T nc = c + es[i].cost;
                if (nc < d[es[i].to]) {
                    d[es[i].to] = nc, pre[s][es[i].to] = i;
                    q.emplace(nc, es[i].to);
                }
            }
        }
    }
};
