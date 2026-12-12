template <typename Cap>
struct FlowWithLowerBounds {
    struct EdgeInfo {
        int from, to;
        Cap lo, hi, flow;   // flow: 直前に成功した計算で流れた量
    };

    int n;
    vector<EdgeInfo> edges;

    explicit FlowWithLowerBounds(int n) : n(n) {}

    // lo <= flow <= hi の辺 from -> to を張り、辺番号を返す
    int add_edge(int from, int to, Cap lo, Cap hi) {
        edges.push_back({from, to, lo, hi, lo});
        return (int)edges.size() - 1;
    }

    // 全頂点で 出る量 = 入る量
    bool circulation() { return feasible(vector<Cap>(n, Cap(0)), -1, -1); }

    // 全頂点で 出る量 - 入る量 = b[v]
    bool b_flow(const vector<Cap>& b) { return feasible(b, -1, -1); }

    // s, t 以外で流量保存する流れのうち、s の (出る量 - 入る量) の最大 / 最小。なければ nullopt
    optional<Cap> max_flow(int s, int t) { return st_flow(s, t, false); }
    optional<Cap> min_flow(int s, int t) { return st_flow(s, t, true); }

private:
    vector<vector<int>> g;   // 残余グラフ。弧 i の逆向きは i ^ 1
    vector<int> to, level, iter, que, path;
    vector<Cap> cap;

    void add_arc(int u, int v, Cap c) {
        g[u].push_back(to.size());
        to.push_back(v), cap.push_back(c);
        g[v].push_back(to.size());
        to.push_back(u), cap.push_back(Cap(0));
    }

    // flow = lo + y (0 <= y <= hi - lo) と置き、y について超頂点 S, T からの最大流で判定する。
    // s >= 0 なら s と t の間に両向きの辺を足し、s, t での保存を問わない
    bool feasible(vector<Cap> need, int s, int t) {
        for (auto& e : edges) {
            if (e.lo > e.hi) return false;
        }
        int S = n, T = n + 1;
        g.assign(n + 2, {});
        to.clear(), cap.clear();
        level.resize(n + 2), iter.resize(n + 2), que.resize(n + 2);
        for (auto& e : edges) {
            add_arc(e.from, e.to, e.hi - e.lo);
            need[e.from] -= e.lo;
            need[e.to] += e.lo;
        }
        // need[v] = (y の出る量) - (y の入る量) にすべき値
        Cap sup = 0, dem = 0;
        for (int v = 0; v < n; v++) {
            if (need[v] > 0) add_arc(S, v, need[v]), sup += need[v];
            if (need[v] < 0) add_arc(v, T, -need[v]), dem -= need[v];
        }
        if (sup != dem) return false;
        if (s >= 0 && s != t) add_arc(s, t, sup), add_arc(t, s, sup);
        augment(S, T);
        for (int i : g[S]) {
            if (cap[i] > 0) return false;
        }
        if (s >= 0 && s != t) fill(cap.end() - 4, cap.end(), Cap(0));
        set_flow();
        return true;
    }

    optional<Cap> st_flow(int s, int t, bool minimize) {
        if (!feasible(vector<Cap>(n, Cap(0)), s, t)) return nullopt;
        if (s == t) return Cap(0);
        // S の弧は飽和、T への弧も飽和しているので、残りの残余グラフで s, t 間に流す
        if (minimize) augment(t, s);
        else augment(s, t);
        set_flow();
        Cap res = 0;
        for (auto& e : edges) {
            if (e.from == s) res += e.flow;
            if (e.to == s) res -= e.flow;
        }
        return res;
    }

    void set_flow() {
        for (int i = 0; i < (int)edges.size(); i++) edges[i].flow = edges[i].lo + cap[2 * i + 1];
    }

    bool bfs(int s, int t) {
        fill(level.begin(), level.end(), -1);
        level[s] = 0;
        int head = 0, tail = 0;
        que[tail++] = s;
        while (head < tail) {
            int v = que[head++];
            for (int i : g[v]) {
                if (cap[i] > 0 && level[to[i]] < 0) {
                    level[to[i]] = level[v] + 1;
                    if (to[i] == t) return true;
                    que[tail++] = to[i];
                }
            }
        }
        return false;
    }

    // Dinic (非再帰)。s != t
    void augment(int s, int t) {
        while (bfs(s, t)) {
            fill(iter.begin(), iter.end(), 0);
            path.clear();   // s から v までの弧
            int v = s;
            while (true) {
                if (v == t) {
                    Cap f = cap[path[0]];
                    for (int i : path) f = min(f, cap[i]);
                    int k = path.size();
                    for (int j = (int)path.size() - 1; j >= 0; j--) {
                        int i = path[j];
                        cap[i] -= f;
                        cap[i ^ 1] += f;
                        if (cap[i] == 0) k = j;
                    }
                    // 最初に容量が尽きた弧の手前から続ける
                    v = to[path[k] ^ 1];
                    path.resize(k);
                    continue;
                }
                int& j = iter[v];
                while (j < (int)g[v].size() && !(cap[g[v][j]] > 0 && level[to[g[v][j]]] == level[v] + 1)) j++;
                if (j < (int)g[v].size()) {
                    path.push_back(g[v][j]);
                    v = to[g[v][j]];
                } else if (v == s) {
                    break;
                } else {
                    // 行き止まり: 戻って、その弧を使わないようにする
                    v = to[path.back() ^ 1];
                    path.pop_back();
                    iter[v]++;
                }
            }
        }
    }
};
