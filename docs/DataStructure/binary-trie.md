# Binary Trie

コード: [`DataStructure/binary-trie.hpp`](../../DataStructure/binary-trie.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Set Xor-Min](https://judge.yosupo.jp/problem/set_xor_min)

## 説明

非負整数の多重集合を 2 進数のトライ木で持つ。追加・削除・個数のほか、ある値との xor の最小・最大、全要素に xor をかけた値での k 番目や、ある値未満の個数を O(B) で求める。

## 使い方

- `BinaryTrie<B> bt`: 値は 0 以上 2^B 未満 (B <= 64、既定 30)。
- `bt.insert(x, k = 1)` / `bt.erase(x, k = 1)`: x を k 個足す / 消す。消すときは x が k 個以上入っていること。O(B)
- `bt.count(x)`: x の個数。`bt.size()`: 全体の個数。O(B)
- `bt.min_xor(x)` / `bt.max_xor(x)`: 要素 y についての (y xor x) の最小値 / 最大値。空でないこと。O(B)
- `bt.kth(k, mask = 0)`: (y xor mask) を小さい順に並べた k 番目 (0-indexed) の値。k < size()。O(B)
- `bt.count_less(x, mask = 0)`: (y xor mask) < x となる y の個数。O(B)

## 注意

- ノードは消さないので、メモリは追加した回数 × B 個のノード。
- 「全要素に xor をかける」操作は、mask を自分で持っておいて各クエリに渡す。

## テスト

[`test/binary-trie/`](../../test/binary-trie/) にジェネレータ・解答・愚直解がある。愚直解は multiset で全部調べる。値が小さい (重複が多い) ケースと 2^30 未満のケース。
