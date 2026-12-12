template <typename T>
struct RangeMode {
    int n, b, k;
    vector<T> vs;
    vector<int> id, st, pos, at;   // pos[st[x], st[x+1]): 値 x の出現位置 (昇順)、pos[at[i]] = i
    vector<P> mid;                 // mid[i * k + j]: ブロック [i, j] の最頻値の (個数, 番号)

    RangeMode(const vector<T>& a)
        : n(a.size()), b(max(1, (int)sqrt(n))), k(n / b), vs(a), id(n), pos(n), at(n), mid(k * k) {
        sort(vs.begin(), vs.end());
        vs.erase(unique(vs.begin(), vs.end()), vs.end());
        int m = vs.size();
        st.assign(m + 1, 0);
        rep(i, n) {
            id[i] = lower_bound(vs.begin(), vs.end(), a[i]) - vs.begin();
            st[id[i] + 1]++;
        }
        rep(x, m) st[x + 1] += st[x];
        vector<int> cnt(st);
        rep(i, n) {
            at[i] = cnt[id[i]]++;
            pos[at[i]] = i;
        }
        rep(i, k) {
            fill(cnt.begin(), cnt.end(), 0);
            int c = 0, x = 0;
            for (int j = i; j < k; j++) {
                for (int p = j * b; p < (j + 1) * b; p++) {
                    int y = id[p], d = ++cnt[y];
                    if (d > c || (d == c && y < x)) c = d, x = y;
                }
                mid[i * k + j] = P(c, x);
            }
        }
    }

    // [l, r) の最頻値 (同数なら最小の値) とその個数
    pair<T, int> query(int l, int r) const {
        if (l >= r) return {T(), 0};
        int bl = (l + b - 1) / b, br = r / b, le = r, rs = r;
        int c = 0, x = 0;
        if (bl < br) {
            tie(c, x) = mid[bl * k + br - 1];
            le = bl * b, rs = br * b;
        }
        // y < x なら c 個、そうでなければ c + 1 個以上あるときだけ更新する
        for (int i = l; i < le; i++) {
            int y = id[i], e = st[y + 1], q = at[i] + c - (y < x);
            if (q >= e || pos[q] >= r) continue;
            while (q + 1 < e && pos[q + 1] < r) q++;
            c = q - at[i] + 1, x = y;
        }
        for (int i = rs; i < r; i++) {
            int y = id[i], s = st[y], q = at[i] - c + (y < x);
            if (q < s || pos[q] < l) continue;
            while (q > s && pos[q - 1] >= l) q--;
            c = at[i] - q + 1, x = y;
        }
        return {vs[x], c};
    }
};
