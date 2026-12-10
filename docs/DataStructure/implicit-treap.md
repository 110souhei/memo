# 平衡二分木で持つ列 (implicit treap)

コード: [`DataStructure/implicit-treap.hpp`](../../DataStructure/implicit-treap.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Dynamic Sequence Range Affine Range Sum](https://judge.yosupo.jp/problem/dynamic_sequence_range_affine_range_sum) (値を {和, 個数}、作用をアフィン変換に)
- [ ] [ABC237 D - LR insertion](https://atcoder.jp/contests/abc237/tasks/abc237_d) (`insert` だけ。deque でも解ける)

## 説明

列を、添字 (左部分木の大きさ) をキーにした treap で持つ。分割と併合を組み合わせて、位置への挿入・削除、区間の反転、区間への作用、区間の集約をどれも期待 O(log N) で行う。遅延セグメント木と同じ形 (f, g, h, 単位元) で使える。

## 使い方

- `ImplicitTreap tr(f, g, h, ti, ei)` / `ImplicitTreap tr(v, f, g, h, ti, ei)`: 空、または配列 v から作る
  - `f(T, T) -> T`: 値の結合、`g(T, E) -> T`: 作用、`h(E, E) -> E`: 作用の合成 (先に a、後で b を `h(a, b)`)、`ti`: f の単位元、`ei`: 作用の単位元
  - 区間の和に加算するときなどは、遅延セグメント木と同じく値に個数を持たせる
- `tr.size()`
- `tr.insert(pos, x)`: 位置 pos (0 始まり) の前に x を入れる。`tr.push_back(x)`
- `tr.erase(pos)`: 位置 pos を消す
- `tr.prod(l, r)`: [l, r) の集約 (空なら ti)。`tr.get(pos)`、`tr.set(pos, x)`
- `tr.apply(l, r, x)`: [l, r) に作用 x
- `tr.reverse(l, r)`: [l, r) を反転
- `tr.to_vector()`: 列全体

## 注意

- 反転のため逆順の集約も持つので、f は可換でなくてよい (その分 f の呼び出しは 2 倍)。
- E は `!=` で比べられること。
- 削除した頂点のメモリは再利用しない。
- 再帰の深さは期待 O(log N)。
- 手元で N = Q = 5 × 10^5 のアフィン作用・和で約 1.0 秒。

## テスト

[`test/implicit-treap/`](../../test/implicit-treap/) にジェネレータ・解答・愚直解がある。愚直解は `vector` をそのまま操作する。和とアフィン作用の木と、可換でない多項式ハッシュの木の 2 本を同じ操作で動かして比べる。空の列・空の区間を含む。
