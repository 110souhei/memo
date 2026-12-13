// Functional graph utilities for f: [0, n) -> [0, n)
struct FunctionalGraph {
    int n;
    std::vector<int> f;
    int LOG;
    std::vector<std::vector<int>> up;
    std::vector<int> dist_;
    std::vector<int> cycleLen_;
    std::vector<int> root_;

    // コンストラクタ: f から必要な情報を  O(n log n) で作る
    explicit FunctionalGraph(const std::vector<int>& f_in)
        : n((int)f_in.size()), f(f_in) {
        // binary lifting 用の高さ: 2^LOG > n (jump は歩数を n 未満に縮めてから使う)
        LOG = 1;
        while ((1 << LOG) <= n) ++LOG;
        up.assign(LOG, std::vector<int>(n));

        // up[0]
        for (int v = 0; v < n; ++v) up[0][v] = f[v];
        // up[i]
        for (int k = 1; k < LOG; ++k)
            for (int v = 0; v < n; ++v)
                up[k][v] = up[k - 1][up[k - 1][v]];

        dist_.assign(n, -1);
        cycleLen_.assign(n, 0);
        root_.assign(n, -1);

        std::vector<int> state(n, 0), pos(n, -1);
        std::vector<int> st;
        for (int r = 0; r < n; ++r) {
            if (state[r]) continue;
            st.clear();
            int cur = r;
            while (state[cur] == 0) {
                state[cur] = 1;
                pos[cur] = (int)st.size();
                st.push_back(cur);
                cur = f[cur];
            }
            if (state[cur] == 1) { // cycle found
                int cycle_start_idx = pos[cur];
                int clen = (int)st.size() - cycle_start_idx;
                for (int i = cycle_start_idx; i < (int)st.size(); ++i) {
                    int node = st[i];
                    dist_[node] = 0;
                    cycleLen_[node] = clen;
                    root_[node] = node;
                }
                for (int i = cycle_start_idx - 1; i >= 0; --i) {
                    int node = st[i];
                    int to = f[node];
                    dist_[node] = dist_[to] + 1;
                    cycleLen_[node] = cycleLen_[to];
                    root_[node] = root_[to];
                }
            } else { // already processed component
                for (int i = (int)st.size() - 1; i >= 0; --i) {
                    int node = st[i];
                    int to = f[node];
                    dist_[node] = dist_[to] + 1;
                    cycleLen_[node] = cycleLen_[to];
                    root_[node] = root_[to];
                }
            }
            for (int v : st) state[v] = 2;
        }
    }

    // v がサイクルに到達するまでのステップ数
    int dist(int v) const { return dist_[v]; }

    // v が属するサイクルの長さ
    int cycle_len(int v) const { return cycleLen_[v]; }

    // u, v が同じサイクルに到達するか
    bool same_cycle(int u, int v) const { return root_[u] == root_[v]; }

    // f を k 回適用した結果。サイクルに入った後の歩数は周期で割った余りにする。O(log n)
    int jump(int v, long long k) const {
        if (k > dist_[v]) k = dist_[v] + (k - dist_[v]) % cycleLen_[v];
        int node = v;
        for (int i = 0; i < LOG; ++i)
            if (k >> i & 1) node = up[i][node];
        return node;
    }
};
