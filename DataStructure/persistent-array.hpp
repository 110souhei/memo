// 永続配列。1 点を変えるたびに根から葉までの O(log N) 個のノードだけを作り直し、前の版を残す

template <typename T>
struct PersistentArray {
    struct Node {
        int l, r;
        T val;                     // 叶ノードにのみ使用
    };

    int n;                          // 配列の長さ
    std::vector<Node> d;            // ノードプール
    std::vector<int> roots;         // 版ごとの根ノード番号

    // 配列 a で構築する。版 0 は a
    explicit PersistentArray(const std::vector<T>& a) : n((int)a.size()), d(), roots() {
        d.reserve(4 * n + 10); // 余裕を持って確保
        d.push_back({0, 0, T{}}); // dummy node 0 (unused)
        roots.push_back(build(a, 0, n));
    }

    // ----------- 取得 -----------
    // ver 版の i 番目の値を取得 (0-indexed)
    T get(int ver, int i) const {
        int t = roots[ver];
        int nl = 0, nr = n;
        while (nr - nl > 1) {
            int m = nl + (nr - nl) / 2;
            if (i < m) { t = d[t].l; nr = m; }
            else       { t = d[t].r; nl = m; }
        }
        return d[t].val;
    }

    // ----------- 変更 -----------
    // ver 版の i 番目を x に変更した新版の根ノード番号を返す
    // 新しい版の id は roots.size() となる
    int set(int ver, int i, const T& x) {
        int new_root = update(roots[ver], 0, n, i, x);
        roots.push_back(new_root);
        return int(roots.size()) - 1;
    }

    // ----------- 内部関数 -----------
private:
    // ノードを新規確保
    int new_node(int l, int r, const T& val) {
        d.push_back({l, r, val});
        return (int)d.size() - 1;
    }

    // 配列 a をビルドして根を返す
    int build(const std::vector<T>& a, int nl, int nr) {
        if (nr - nl == 1) return new_node(0, 0, a[nl]);   // 叶ノード
        int m = nl + (nr - nl) / 2;
        int L = build(a, nl, m);
        int R = build(a, m, nr);
        return new_node(L, R, T{});                      // 内部ノード
    }

    // 版 t の i 番目を x に更新した新根を返す (再帰)
    int update(int t, int nl, int nr, int i, const T& x) {
        if (nr - nl == 1)          // 叶ノード
            return new_node(0, 0, x);
        int m = nl + (nr - nl) / 2;
        int L = d[t].l, R = d[t].r;
        if (i < m) L = update(L, nl, m, i, x);
        else       R = update(R, m, nr, i, x);
        return new_node(L, R, T{});   // 内部ノードを再生成
    }
};
