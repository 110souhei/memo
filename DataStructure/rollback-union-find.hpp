// 操作を取り消せる Union-Find。経路圧縮をしないので find は O(log N)
struct RollbackUnionFind {
    vector<int> d;   // 根なら -(サイズ)、そうでなければ親
    vector<pair<int, int>> hist;   // {書き換えた位置, 元の値} を 2 つずつ
    int comp;

    explicit RollbackUnionFind(int n) : d(n, -1), comp(n) {}

    int find(int x) const {
        while (d[x] >= 0) x = d[x];
        return x;
    }
    bool same(int a, int b) const { return find(a) == find(b); }
    int size(int x) const { return -d[find(x)]; }

    // 併合したら true。同じ成分でも 1 回の操作として記録する (undo で取り消せる)
    bool unite(int a, int b) {
        a = find(a), b = find(b);
        hist.emplace_back(a, d[a]);
        hist.emplace_back(b, d[b]);
        if (a == b) return false;
        if (d[a] > d[b]) swap(a, b);
        d[a] += d[b];
        d[b] = a;
        comp--;
        return true;
    }

    // 直前の unite を取り消す
    void undo() {
        auto [b, vb] = hist.back();
        hist.pop_back();
        auto [a, va] = hist.back();
        hist.pop_back();
        if (d[a] != va || d[b] != vb) comp++;
        d[a] = va, d[b] = vb;
    }

    // これまでの unite の回数。rollback(t) で、その時点まで戻す
    int snapshot() const { return hist.size() / 2; }
    void rollback(int t) {
        while ((int)hist.size() / 2 > t) undo();
    }

    int count() const { return comp; }
};
