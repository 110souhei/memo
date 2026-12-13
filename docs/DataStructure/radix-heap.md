# Radix Heap

コード: [`DataStructure/radix-heap.hpp`](../../DataStructure/radix-heap.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Shortest Path](https://judge.yosupo.jp/problem/shortest_path) (Dijkstra の優先度付きキューとして使う)

## 説明

取り出すキーが単調に増える場合 (Dijkstra など) に使う最小優先度付きキュー。キーは `unsigned long long`。最後に取り出したキー `last` とのビットの違いでバケットに分け、`bucket[0]` が空になったら最小の空でないバケットを配り直す。各要素はバケットを下がるだけなので、償却 O(log C) (C はキーの範囲、ここでは 64)。

## 使い方

```cpp
RadixHeap<int> pq;                    // 値の型 V
pq.push(0, s);                        // (キー, 値)
while (!pq.empty()) {
    auto [d, v] = pq.pop();           // キー最小のもの
    if (d > dist[v]) continue;
    for (auto& e : g[v]) if (dist[e.to] > d + e.cost) {
        dist[e.to] = d + e.cost;
        pq.push(dist[e.to], e.to);
    }
}
```

- `push(key, v)`: 償却 O(1)。`key` は最後に `pop` したキー以上でなければならない
- `pop()`: 償却 O(log C)。同じキーが複数あるときはどれを返すかは決まっていない
- `size()` / `empty()`: O(1)

## 注意

- 負のキーや、最後に取り出したキーより小さいキーは入れられない (壊れる)
- 空のときに `pop` を呼んではいけない

## テスト

`test/radix-heap/`: push (直前に取り出したキー以上) / pop / size をランダムに行い、取り出したキーを `multiset` と比べる。キーの差は 0〜10 (同じキーが多い) と 0〜2^58 (上位のバケット) を混ぜる。`gen <seed> big` は 10^6 回の操作でキーは 5×10^17 程度まで。
