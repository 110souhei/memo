template <typename S>
vector<array<int, 3>> run_enumerate(const S& s) {
    int n = s.size();
    vector<array<int, 3>> res;
    // 周期 p のまま左右に伸ばせない [l, r) だけを (l, r, p) の形で入れる
    auto add = [&](int p, int l, int r) {
        if (r - l < 2 * p) return;
        if (l > 0 && s[l - 1] == s[l - 1 + p]) return;
        if (r < n && s[r] == s[r - p]) return;
        res.push_back({l, r, p});
    };
    vector<typename S::value_type> t;
    vector<int> za, zb;
    auto calc_z = [&](vector<int>& z) {
        int k = t.size();
        z.assign(k, 0);
        for (int i = 1, l = 0, r = 0; i < k; i++) {
            if (i < r) z[i] = min(r - i, z[i - l]);
            while (i + z[i] < k && t[z[i]] == t[i + z[i]]) z[i]++;
            if (i + z[i] > r) l = i, r = i + z[i];
        }
    };
    vector<pair<int, int>> st{{0, n}};
    while (!st.empty()) {
        auto [l, r] = st.back();
        st.pop_back();
        if (r - l < 2) continue;
        // [l, r) に収まり、m をまたぐものを探す
        int m = (l + r) / 2, a = m - l, b = r - m;
        st.push_back({l, m});
        st.push_back({m, r});
        // za: S[m, r) + S[l, r)、zb: rev(S[l, m)) + rev(S[l, r))
        t.assign(s.begin() + m, s.begin() + r);
        t.insert(t.end(), s.begin() + l, s.begin() + r);
        calc_z(za);
        t.assign(s.rend() - m, s.rend() - l);
        t.insert(t.end(), s.rend() - r, s.rend() - l);
        calc_z(zb);
        // m より左に p 文字以上ある
        for (int p = 1; p <= a; p++) {
            int x = min(a - p, zb[p]), y = min(b, za[a + b - p]);
            if (y > 0) add(p, m - p - x, m + y);
        }
        // m より左が p 文字未満 (右に p 文字以上ある)
        for (int p = 1; p <= b; p++) {
            int x = min(a, zb[a + b - p]), y = min(b - p, za[p]);
            if (0 < x && x < p) add(p, m - x, m + p + y);
        }
    }
    // 同じ [l, r) では最小の p だけが最小周期 (残りはその倍数)
    sort(res.begin(), res.end());
    int k = 0;
    for (auto [l, r, p] : res) {
        if (k > 0 && res[k - 1][1] == l && res[k - 1][2] == r) continue;
        res[k++] = {p, l, r};
    }
    res.resize(k);
    sort(res.begin(), res.end());
    return res;
}
