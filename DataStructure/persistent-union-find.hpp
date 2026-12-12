// 完全永続 Union-Find。どの版からでも unite して新しい版を作れる
// 永続配列 (B 分木の経路コピー) の上で、経路圧縮なし・サイズで併合する
struct PersistentUnionFind {
    static constexpr int LG = 3, B = 1 << LG;
    // 最下段のノードは値 (根なら -(サイズ)、そうでなければ親)、それより上は子のノード番号
    vector<array<int, B>> node;
    vector<int> root;   // root[v]: 版 v の木の根
    int dep = 1, fresh = 0;   // fresh 以降のノードは今の unite で作ったもの (書き換えてよい)

    explicit PersistentUnionFind(int n) {
        while ((1LL << (LG * dep)) < n) dep++;
        // 初期状態は全部 -1 なので、各段 1 つのノードを共有する
        array<int, B> a;
        a.fill(-1);
        node.push_back(a);
        for (int i = 1; i < dep; i++) {
            a.fill(i - 1);
            node.push_back(a);
        }
        root.push_back(dep - 1);
    }

    int get(int r, int i) const {
        for (int s = LG * (dep - 1); s > 0; s -= LG) r = node[r][i >> s & (B - 1)];
        return node[r][i & (B - 1)];
    }
    int own(int x) {
        if (x >= fresh) return x;
        auto a = node[x];
        node.push_back(a);
        return node.size() - 1;
    }
    int set(int r, int i, int x) {
        r = own(r);
        int cur = r;
        for (int s = LG * (dep - 1); s > 0; s -= LG) {
            int c = i >> s & (B - 1);
            int ch = own(node[cur][c]);
            node[cur][c] = ch;
            cur = ch;
        }
        node[cur][i & (B - 1)] = x;
        return r;
    }
    // 版の根 r で x の根を返し、v にその値 (-(サイズ)) を入れる
    int find(int r, int x, int& v) const {
        while ((v = get(r, x)) >= 0) x = v;
        return x;
    }

    int leader(int ver, int x) const {
        int v;
        return find(root[ver], x, v);
    }
    bool same(int ver, int a, int b) const { return leader(ver, a) == leader(ver, b); }
    int size(int ver, int x) const {
        int v;
        find(root[ver], x, v);
        return -v;
    }

    // 版 ver に辺 (a, b) を足した新しい版の番号を返す。同じ成分でも新しい番号を返す (中身は ver と同じ)
    int unite(int ver, int a, int b) {
        int r = root[ver], va, vb;
        a = find(r, a, va), b = find(r, b, vb);
        if (a != b) {
            if (va > vb) swap(a, b), swap(va, vb);
            fresh = node.size();
            r = set(r, a, va + vb);
            r = set(r, b, a);
        }
        root.push_back(r);
        return root.size() - 1;
    }
};
