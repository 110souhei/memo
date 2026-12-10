// 回文木 (eertree)。頂点 0 は長さ -1、頂点 1 は長さ 0 の根。頂点 2 以降が異なる回文に 1 対 1 で対応する
template <int K = 26, char BASE = 'a'>
struct PalindromicTree {
    vector<array<int, K>> to;
    vector<int> len, link, par, cnt, suf;   // par: 両端を 1 文字ずつ削った回文、cnt: 最長回文接尾辞になった回数、suf[i]: s[0..i] の最長回文接尾辞の頂点
    string s;
    int last = 1;

    PalindromicTree() {
        new_node(-1, 0, -1);
        new_node(0, 0, -1);
    }
    explicit PalindromicTree(const string& t) : PalindromicTree() {
        for (char c : t) add(c);
    }

    void add(char ch) {
        int i = s.size(), c = ch - BASE;
        s += ch;
        int cur = get_link(last, i);
        if (to[cur][c] >= 0) {
            last = to[cur][c];
        } else {
            int v = new_node(len[cur] + 2, len[cur] == -1 ? 1 : to[get_link(link[cur], i)][c], cur);
            to[cur][c] = v;
            last = v;
        }
        cnt[last]++;
        suf.push_back(last);
    }

    int size() const { return to.size(); }

    // 各頂点の回文が s に現れる回数
    vector<long long> occurrences() const {
        vector<long long> res(cnt.begin(), cnt.end());
        for (int v = size() - 1; v >= 2; v--) res[link[v]] += res[v];
        return res;
    }

private:
    int new_node(int l, int lk, int p) {
        array<int, K> a;
        a.fill(-1);
        to.push_back(a);
        len.push_back(l), link.push_back(lk), par.push_back(p), cnt.push_back(0);
        return to.size() - 1;
    }
    // v から接尾辞リンクをたどり、s[i - 1 - len] == s[i] となる最初の頂点
    int get_link(int v, int i) const {
        while (true) {
            int j = i - 1 - len[v];
            if (j >= 0 && s[j] == s[i]) return v;
            v = link[v];
        }
    }
};
