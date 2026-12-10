# Cartesian Tree

コード: [`DataStructure/cartesian-tree.hpp`](../../DataStructure/cartesian-tree.hpp)

参考: [Cartesian Tree の実装 〜 stack を用いた O(N) 時間構築 (けんちょんの競プロ精進記録)](https://drken1215.hatenablog.com/entry/2023/10/19/025800) (issue #24)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Cartesian Tree](https://judge.yosupo.jp/problem/cartesian_tree) (ページが JavaScript 描画のため、実在は GitHub の library-checker-problems で確認)
- [ ] [AGC005 B - Minimum Sum](https://atcoder.jp/contests/agc005/tasks/agc005_b) (`L`, `R` で各要素が最小になる区間の数を数える)

## 説明

数列から作る二分木。根は数列全体の最小値で、その左の区間の最小値が左の子、右の区間の最小値が右の子、…と再帰的に決まる。添字で見ると二分探索木 (通りがけ順が元の数列の順)、値で見るとヒープになっている。

最小値で区間を左右に分けていく分割統治と相性がよい (例: すべての区間の最小値の和)。スタックを使って O(N) で作る。

- 同じ値が複数あるときは、左にある方を祖先にする (参考記事と同じ)。
- 比較関数を `greater<T>` にすると、最大値を根にする版になる。

## 使い方

- `CartesianTree<T> ct(a)`: `vector<T> a` から、最小値を根にして作る。O(N)
- `CartesianTree<T, greater<T>> ct(a)`: 最大値を根にして作る。
- `ct.root`: 根の添字 (a が空なら -1)。
- `ct.par[v]`, `ct.left[v]`, `ct.right[v]`: 親・左の子・右の子の添字 (いなければ -1)。
- `ct.L[v]`, `ct.R[v]`: 頂点 v の部分木が表す区間 [L[v], R[v])。a[v] はこの区間の最小値 (最大値版なら最大値) で、この区間はそうなる極大の区間。
  - 例: すべての区間の最小値の和は、各 v について a[v] * (v - L[v] + 1) * (R[v] - v) を足したもの。

## 注意

- 0-indexed。
- Library Checker の出力形式 (根は自分自身を親とする) に合わせるときは、`par[v] == -1` なら v を出力する。

## テスト

[`test/cartesian-tree/`](../../test/cartesian-tree/) にジェネレータ・解答・愚直解がある。愚直解は定義どおりに再帰で木を作る。
