template <typename T>
long long inversion_count(const vector<T>& a) {
    vector<T> xs(a);
    sort(xs.begin(), xs.end());
    xs.erase(unique(xs.begin(), xs.end()), xs.end());
    int m = xs.size();
    vector<int> bit(m + 1, 0);
    long long res = 0;
    for (int i = 0; i < (int)a.size(); i++) {
        int k = lower_bound(xs.begin(), xs.end(), a[i]) - xs.begin() + 1;
        int s = 0;
        for (int j = k; j > 0; j -= j & -j) s += bit[j];
        res += i - s;
        for (int j = k; j <= m; j += j & -j) bit[j]++;
    }
    return res;
}
