template <typename T>
vector<int> lis_ending(const vector<T>& a, bool strict = true) {
    int n = a.size();
    vector<T> d;
    vector<int> res(n);
    for (int i = 0; i < n; i++) {
        auto it = strict ? lower_bound(d.begin(), d.end(), a[i]) : upper_bound(d.begin(), d.end(), a[i]);
        res[i] = it - d.begin() + 1;
        if (it == d.end()) d.push_back(a[i]);
        else *it = a[i];
    }
    return res;
}

template <typename T>
vector<int> lis(const vector<T>& a, bool strict = true) {
    auto e = lis_ending(a, strict);
    int need = 0;
    for (int x : e) need = max(need, x);
    vector<int> idx;
    for (int i = (int)a.size() - 1; i >= 0 && need > 0; i--) {
        if (e[i] != need) continue;
        if (!idx.empty() && !(strict ? a[i] < a[idx.back()] : a[i] <= a[idx.back()])) continue;
        idx.push_back(i);
        need--;
    }
    reverse(idx.begin(), idx.end());
    return idx;
}
