// interval heap: d[2k], d[2k + 1] を組 k の最小・最大とし、組 k の区間が子の組 2k + 1, 2k + 2 の区間を含む
// 要素数が奇数のとき、最後の組は 1 要素だけ (最小と最大を兼ねる)
template <typename T, typename C = less<T>>
struct DoubleEndedPriorityQueue {
    vector<T> d;
    C comp;

    explicit DoubleEndedPriorityQueue(C comp = C()) : comp(comp) {}
    explicit DoubleEndedPriorityQueue(vector<T> v, C comp = C()) : d(std::move(v)), comp(comp) {
        int n = d.size();
        for (int i = (n - 1) / 2 * 2; i >= 0; i -= 2) {
            if (i + 1 >= n) continue;
            if (this->comp(d[i + 1], d[i])) swap(d[i], d[i + 1]);
            down_min(i, std::move(d[i]));
            down_max(i + 1, std::move(d[i + 1]));
        }
    }

    int size() const { return d.size(); }
    bool empty() const { return d.empty(); }
    const T& min() const { return d[0]; }
    const T& max() const { return d[d.size() > 1]; }

    void push(T x) {
        int i = d.size();
        d.push_back(x);
        if ((i & 1) && comp(x, d[i - 1])) {
            d[i] = std::move(d[i - 1]);
            i--;
        }
        if (i >= 2 && comp(x, d[parent(i)])) {
            for (int p; i >= 2 && comp(x, d[p = parent(i)]); i = p) d[i] = std::move(d[p]);
        } else {
            for (int p; i >= 2 && comp(d[p = parent(i) + 1], x); i = p) d[i] = std::move(d[p]);
        }
        d[i] = std::move(x);
    }

    T pop_min() {
        if (d.size() == 1) return take_back();
        T res = std::move(d[0]);
        down_min(0, take_back());
        return res;
    }
    T pop_max() {
        if (d.size() <= 2) return take_back();
        T res = std::move(d[1]);
        down_max(1, take_back());
        return res;
    }

private:
    // 親の組の最小側の添字
    static int parent(int i) { return (i / 2 - 1) / 2 * 2; }

    T take_back() {
        T x = std::move(d.back());
        d.pop_back();
        return x;
    }

    // 空いた最小側の i に x を入れ、下に沈める
    void down_min(int i, T x) {
        int n = d.size();
        while (2 * i + 2 < n) {
            int c = 2 * i + 2;
            if (c + 2 < n && comp(d[c + 2], d[c])) c += 2;
            if (!comp(d[c], x)) break;
            d[i] = std::move(d[c]);
            i = c;
            if (i + 1 < n && comp(d[i + 1], x)) swap(d[i + 1], x);
        }
        d[i] = std::move(x);
    }

    // 空いた最大側の i に x を入れ、下に沈める。最後の組が 1 要素なら、その要素 (添字は偶数) を最大側とみなす
    void down_max(int i, T x) {
        int n = d.size();
        while (2 * i < n) {
            int c = std::min(2 * i + 1, n - 1), r = std::min(c + 2, n - 1);
            if (comp(d[c], d[r])) c = r;
            if (!comp(x, d[c])) break;
            d[i] = std::move(d[c]);
            i = c;
            if ((i & 1) && comp(x, d[i - 1])) swap(d[i - 1], x);
        }
        d[i] = std::move(x);
    }
};
