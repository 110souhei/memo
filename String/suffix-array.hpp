template <typename S>
vector<int> suffix_array(const S& s) {
    int n = s.size();
    if (n == 0) return {};
    vector<int> sa(n), rnk(n), tmp(n), cnt(n + 1);
    {
        vector<pair<long long, int>> v(n);
        for (int i = 0; i < n; i++) v[i] = {(long long)s[i], i};
        sort(v.begin(), v.end());
        for (int i = 0, c = 0; i < n; i++) {
            if (i > 0 && v[i].first != v[i - 1].first) c++;
            rnk[v[i].second] = c;
            sa[i] = v[i].second;
        }
    }
    vector<int> p(n);
    for (int k = 1; k < n; k <<= 1) {
        if (rnk[sa[n - 1]] == n - 1) break;
        int m = 0;
        for (int i = n - k; i < n; i++) p[m++] = i;
        for (int i : sa) {
            if (i >= k) p[m++] = i - k;
        }
        fill(cnt.begin(), cnt.end(), 0);
        for (int i = 0; i < n; i++) cnt[rnk[i] + 1]++;
        for (int i = 0; i < n; i++) cnt[i + 1] += cnt[i];
        for (int i : p) sa[cnt[rnk[i]]++] = i;
        auto key2 = [&](int i) { return i + k < n ? rnk[i + k] : -1; };
        tmp[sa[0]] = 0;
        for (int i = 1; i < n; i++) {
            int a = sa[i - 1], b = sa[i];
            tmp[b] = tmp[a] + (rnk[a] != rnk[b] || key2(a) != key2(b));
        }
        swap(rnk, tmp);
    }
    return sa;
}

template <typename S>
vector<int> lcp_array(const S& s, const vector<int>& sa) {
    int n = s.size();
    if (n == 0) return {};
    vector<int> rnk(n), lcp(n - 1);
    for (int i = 0; i < n; i++) rnk[sa[i]] = i;
    for (int i = 0, h = 0; i < n; i++) {
        if (h > 0) h--;
        if (rnk[i] == 0) continue;
        int j = sa[rnk[i] - 1];
        while (j + h < n && i + h < n && s[j + h] == s[i + h]) h++;
        lcp[rnk[i] - 1] = h;
    }
    return lcp;
}
