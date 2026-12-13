// 単調な最小優先度付きキュー (radix heap)。キーは unsigned 64 bit で、最後に取り出したキー以上だけを入れられる (Dijkstra 向け)
template <class V>
struct RadixHeap {
    using K = unsigned long long;
    vector<pair<K, V>> bucket[65];   // bucket[i]: 最後に取り出したキーと異なる最上位ビットが i - 1 のもの
    K last = 0;
    size_t sz = 0;

    size_t size() const { return sz; }
    bool empty() const { return sz == 0; }

    void push(K key, V v) {
        sz++;
        bucket[bit(key ^ last)].emplace_back(key, v);
    }

    // キーが最小のものを 1 つ取り出す (同じキーが複数あればどれか)
    pair<K, V> pop() {
        if (bucket[0].empty()) {
            int i = 1;
            while (bucket[i].empty()) i++;
            last = min_element(bucket[i].begin(), bucket[i].end(),
                               [](const auto& a, const auto& b) { return a.first < b.first; })->first;
            // bucket[i] の要素は新しい last と i - 1 ビット目より下でしか違わないので、i より小さいバケットへ移る
            for (auto& e : bucket[i]) bucket[bit(e.first ^ last)].push_back(move(e));
            bucket[i].clear();
        }
        sz--;
        pair<K, V> res = move(bucket[0].back());
        bucket[0].pop_back();
        return res;
    }

private:
    static int bit(K x) { return x == 0 ? 0 : 64 - __builtin_clzll(x); }
};
