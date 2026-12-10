struct Mo {
    int n;
    vector<pair<int, int>> qs;

    explicit Mo(int n) : n(n) {}

    // 区間 [l, r) のクエリを足す
    void add(int l, int r) { qs.emplace_back(l, r); }

    // add_left(i) / add_right(i): 要素 i を左端 / 右端に入れる
    // erase_left(i) / erase_right(i): 左端 / 右端の要素 i を出す
    // out(k): 今の区間が k 番目のクエリの区間になっている
    template <typename AL, typename AR, typename EL, typename ER, typename O>
    void run(const AL& add_left, const AR& add_right, const EL& erase_left, const ER& erase_right, const O& out) {
        int q = qs.size();
        if (q == 0) return;
        int B = max(1, (int)(n / sqrt((double)q)));
        vector<int> ord(q);
        iota(ord.begin(), ord.end(), 0);
        sort(ord.begin(), ord.end(), [&](int a, int b) {
            int ba = qs[a].first / B, bb = qs[b].first / B;
            if (ba != bb) return ba < bb;
            return (ba & 1) ? qs[a].second > qs[b].second : qs[a].second < qs[b].second;
        });
        int l = 0, r = 0;
        for (int k : ord) {
            auto [ql, qr] = qs[k];
            while (l > ql) add_left(--l);
            while (r < qr) add_right(r++);
            while (l < ql) erase_left(l++);
            while (r > qr) erase_right(--r);
            out(k);
        }
    }

    // 左右で同じ処理をするとき
    template <typename A, typename E, typename O>
    void run(const A& add, const E& erase, const O& out) {
        run(add, add, erase, erase, out);
    }
};
