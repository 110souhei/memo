// ライブラリ単体: 静的配列に対する範囲頻度クエリ
template <typename T>
struct RangeFrequency {
    vector<pair<T, int>> data; // (value, index), sorted by value then index

    explicit RangeFrequency(const vector<T>& a) : data(a.size()) {
        rep(i, a.size()) data[i] = {a[i], i};
        sort(data.begin(), data.end());
    }

    // [l, r) における a[i] == x の個数
    int count(int l, int r, T x) const {
        if (l >= r) return 0;
        auto it = lower_bound(data.begin(), data.end(), make_pair(x, -1));
        if (it == data.end() || it->first != x) return 0;
        auto it_end = upper_bound(data.begin(), data.end(), make_pair(x, numeric_limits<int>::max()));
        int start = it - data.begin();
        int end = it_end - data.begin();
        auto low = lower_bound(data.begin() + start, data.begin() + end, make_pair(x, l));
        auto high = lower_bound(data.begin() + start, data.begin() + end, make_pair(x, r));
        return high - low;
    }
};
