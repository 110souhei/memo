template <int K = 26, char BASE = 'a'>
struct AhoCorasick {
    vector<array<int, K>> to;
    vector<int> fail, order, pat_node;
    vector<long long> cnt;   // build 後: その頂点で終わるパターン (接尾辞として含むものも) の個数

    AhoCorasick() { new_node(); }

    // パターンを足し、その番号を返す
    int add(const string& s) {
        int v = 0;
        for (char ch : s) {
            int k = ch - BASE;
            if (to[v][k] < 0) {
                int u = new_node();
                to[v][k] = u;
            }
            v = to[v][k];
        }
        cnt[v]++;
        pat_node.push_back(v);
        return pat_node.size() - 1;
    }

    void build() {
        queue<int> q;
        for (int k = 0; k < K; k++) {
            if (to[0][k] < 0) to[0][k] = 0;
            else fail[to[0][k]] = 0, q.push(to[0][k]);
        }
        while (!q.empty()) {
            int v = q.front();
            q.pop();
            order.push_back(v);
            cnt[v] += cnt[fail[v]];
            for (int k = 0; k < K; k++) {
                int u = to[v][k];
                if (u < 0) {
                    to[v][k] = to[fail[v]][k];
                } else {
                    fail[u] = to[fail[v]][k];
                    q.push(u);
                }
            }
        }
    }

    int size() const { return to.size(); }

    // 頂点 v から文字 ch で進んだ先 (build 後)
    int next(int v, char ch) const { return to[v][ch - BASE]; }

    // t の中のパターンの出現回数の合計 (build 後)
    long long count(const string& t) const {
        long long res = 0;
        for (int v = 0, i = 0; i < (int)t.size(); i++) {
            v = to[v][t[i] - BASE];
            res += cnt[v];
        }
        return res;
    }

    // パターンごとの t の中の出現回数 (build 後)
    vector<long long> count_each(const string& t) const {
        vector<long long> vis(size(), 0);
        for (int v = 0, i = 0; i < (int)t.size(); i++) {
            v = to[v][t[i] - BASE];
            vis[v]++;
        }
        for (int i = (int)order.size() - 1; i >= 0; i--) vis[fail[order[i]]] += vis[order[i]];
        vector<long long> res;
        for (int v : pat_node) res.push_back(vis[v]);
        return res;
    }

private:
    int new_node() {
        array<int, K> a;
        a.fill(-1);
        to.push_back(a);
        fail.push_back(0);
        cnt.push_back(0);
        return to.size() - 1;
    }
};
