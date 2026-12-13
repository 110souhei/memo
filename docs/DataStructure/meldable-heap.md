# 併合可能なヒープ (Leftist Heap)

コード: [`DataStructure/meldable-heap.hpp`](../../DataStructure/meldable-heap.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- (候補なし)

## 説明

複数の最小ヒープを 1 つのノードプールで管理し、2 つのヒープの併合を O(log N) で行う。ヒープは根の番号 (`int`) で表し、`-1` が空のヒープ。ヒープ全体への加算は根に遅延値を置くだけなので O(1)。

leftist heap は「右の枝の長さ (rank) が左より短い」を保つので、右の枝は O(log N) 段しかない。`meld` は右の枝だけをたどるので、再帰の深さも O(log N)。

## 使い方

```cpp
MeldableHeap<ll> hp;          // MeldableHeap<T, Compare = less<T>>
int a = -1, b = -1;           // 空のヒープ
a = hp.push(a, 5);            // 新しい根を返す
b = hp.push(b, 3);
a = hp.meld(a, b);            // a と b を併合 (b はもう使わない)
hp.add(a, 10);                // a の全要素に 10 を足す
ll x = hp.top(a);             // 最小値 (13)
a = hp.pop(a);                // 最小値を取り除いた新しい根
int s = hp.size(a);           // 要素数
```

- `push` / `pop` / `meld`: O(log N)。戻り値の根で置き換えて使う
- `add` / `top` / `size`: O(1)

## 注意

- 空のヒープに `top` / `pop` を呼んではいけない
- ノードは解放しない。操作の総数ぶんメモリを使う
- `add` は `T` の `+=` と `T()` (零) を使う。`Compare` を `greater<T>` にすると最大ヒープになる

## テスト

`test/meldable-heap/`: 1〜4 個のヒープに push / pop / meld / add / size をランダムに行い、ヒープごとの `multiset` と比べる。`gen <seed> big` は 1000 個のヒープに 5×10^5 回の操作。
