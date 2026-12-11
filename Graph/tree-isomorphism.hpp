// 根付き木の部分木の同型類に番号を振る。子の番号のソート済み列を map で番号にするので衝突しない
// 同じ TreeIsomorphism で処理した木どうしは番号を共有する
struct TreeIsomorphism {
    map<vector<int>, int> ids;   // 子の番号のソート済み列 -> 番号

    // root を根とした各頂点の部分木の番号と、番号の種類数 (これまでに振った番号の数)
    template <typename T>
    pair<vector<int>, int> classify(const Graph<T>& g, int root) {
        int n = g.g.size();
        vector<int> par(n, -1), res(n, -1), ord = {root}, buf;
        ord.reserve(n);
        for (int i = 0; i < (int)ord.size(); i++) {
            int v = ord[i];
            for (auto& e : g.g[v]) {
                if (e.to != par[v]) par[e.to] = v, ord.push_back(e.to);
            }
        }
        for (int i = (int)ord.size() - 1; i >= 0; i--) {
            int v = ord[i];
            buf.clear();
            for (auto& e : g.g[v]) {
                if (e.to != par[v]) buf.push_back(res[e.to]);
            }
            sort(buf.begin(), buf.end());
            auto it = ids.find(buf);
            if (it == ids.end()) it = ids.emplace(buf, (int)ids.size()).first;
            res[v] = it->second;
        }
        return {res, (int)ids.size()};
    }

    // 木の中心 (1 個か 2 個)。次数 1 の頂点を外側から剥がしていく
    template <typename T>
    static vector<int> centers(const Graph<T>& g) {
        int n = g.g.size(), rem = n;
        vector<int> deg(n), cur, nxt;
        for (int v = 0; v < n; v++) {
            deg[v] = g.g[v].size();
            if (deg[v] <= 1) cur.push_back(v);
        }
        while (rem > 2) {
            nxt.clear();
            for (int v : cur) {
                rem--;
                for (auto& e : g.g[v]) {
                    if (--deg[e.to] == 1) nxt.push_back(e.to);
                }
            }
            swap(cur, nxt);
        }
        return cur;
    }

    // 根なし木としての番号 (中心を根にする)。同じ構造体で求めたものどうしは、同型なときに限り等しい
    template <typename T>
    int unrooted_id(const Graph<T>& g) {
        auto c = centers(g);
        int x = classify(g, c[0]).first[c[0]];
        if (c.size() == 2) x = min(x, classify(g, c[1]).first[c[1]]);
        return x;
    }
};

// a を ra で、b を rb で根付けた木が同型か
template <typename T>
bool rooted_tree_isomorphic(const Graph<T>& a, int ra, const Graph<T>& b, int rb) {
    if (a.g.size() != b.g.size()) return false;
    TreeIsomorphism ti;
    return ti.classify(a, ra).first[ra] == ti.classify(b, rb).first[rb];
}

// 根なし木 a, b が同型か
template <typename T>
bool tree_isomorphic(const Graph<T>& a, const Graph<T>& b) {
    if (a.g.size() != b.g.size()) return false;
    TreeIsomorphism ti;
    return ti.unrooted_id(a) == ti.unrooted_id(b);
}
