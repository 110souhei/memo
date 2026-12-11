template <int K = 26, char BASE = 'a'>
struct SuffixAutomaton {
    vector<array<int, K>> to;
    vector<int> len, link, pos;   // pos[v]: v の文字列が S に最初に現れたときの終わりの位置
    int last = 0;

    SuffixAutomaton() { new_node(0, -1, -1); }
    SuffixAutomaton(const string& s) {
        to.reserve(2 * s.size() + 1), len.reserve(2 * s.size() + 1);
        link.reserve(2 * s.size() + 1), pos.reserve(2 * s.size() + 1);
        new_node(0, -1, -1);
        for (char ch : s) extend(ch);
    }

    // 末尾に文字 ch を足す
    void extend(char ch) {
        int c = ch - BASE;
        int cur = new_node(len[last] + 1, -1, len[last]);
        int p = last;
        while (p >= 0 && to[p][c] < 0) to[p][c] = cur, p = link[p];
        if (p < 0) {
            link[cur] = 0;
        } else {
            int q = to[p][c];
            if (len[p] + 1 == len[q]) {
                link[cur] = q;
            } else {
                int cl = new_node(len[p] + 1, link[q], pos[q]);
                to[cl] = to[q];
                while (p >= 0 && to[p][c] == q) to[p][c] = cl, p = link[p];
                link[q] = link[cur] = cl;
            }
        }
        last = cur;
    }

    int size() const { return to.size(); }

    // 状態 v から文字 ch で進んだ先 (なければ -1)
    int next(int v, char ch) const { return to[v][ch - BASE]; }

    // 異なる部分文字列 (空は除く) の個数
    long long count_distinct() const {
        long long res = 0;
        for (int v = 1; v < size(); v++) res += len[v] - len[link[v]];
        return res;
    }

    // t を読んだ先の状態。t が部分文字列でなければ -1
    int find(const string& t) const {
        int v = 0;
        for (char ch : t) {
            v = to[v][ch - BASE];
            if (v < 0) return -1;
        }
        return v;
    }

    bool contains(const string& t) const { return find(t) >= 0; }

    // len の昇順に並べた状態 (先頭は根)
    vector<int> order_by_len() const {
        int n = size(), m = len[last];
        vector<int> c(m + 1, 0), res(n);
        for (int v = 0; v < n; v++) c[len[v]]++;
        for (int i = 1; i <= m; i++) c[i] += c[i - 1];
        for (int v = n - 1; v >= 0; v--) res[--c[len[v]]] = v;
        return res;
    }

    // 状態ごとの出現回数 (endpos の大きさ)。根は |S|
    vector<int> occurrences() const {
        int n = size();
        vector<int> cnt(n, 0);
        // 複製でない状態 (S の接頭辞を表す) だけ len == pos + 1 になる
        for (int v = 1; v < n; v++) cnt[v] = len[v] == pos[v] + 1;
        vector<int> ord = order_by_len();
        for (int i = n - 1; i > 0; i--) cnt[link[ord[i]]] += cnt[ord[i]];
        return cnt;
    }

    // t との最長共通部分文字列 {長さ, S での開始位置, t での開始位置}
    tuple<int, int, int> lcs(const string& t) const {
        int v = 0, l = 0, best = 0, si = 0, ti = 0;
        for (int i = 0; i < (int)t.size(); i++) {
            int c = t[i] - BASE;
            while (v > 0 && to[v][c] < 0) v = link[v], l = len[v];
            if (to[v][c] >= 0) v = to[v][c], l++;
            if (l > best) best = l, si = pos[v] - l + 1, ti = i - l + 1;
        }
        return {best, si, ti};
    }

private:
    int new_node(int l, int lk, int p) {
        array<int, K> a;
        a.fill(-1);
        to.push_back(a);
        len.push_back(l);
        link.push_back(lk);
        pos.push_back(p);
        return to.size() - 1;
    }
};
