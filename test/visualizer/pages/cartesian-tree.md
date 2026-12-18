title: Cartesian 木
lead: 数列の最小値を根にして左右に分けることをくり返した木を、スタックを使って左から 1 回見るだけで作る。
source: DataStructure/cartesian-tree.hpp
category: Tree
complexity: O(N)

## 定義
数列の最小値を根にし、その左側の部分から作った木を左の子、右側の部分から作った木を右の子にする。これをくり返してできる二分木を Cartesian 木という。区間 [l, r] の最小値は、l と r の LCA の値になる。また、頂点 i の部分木は、A[i] が最小値になるいちばん広い区間を表す。

左から順に 1 つずつ加えていくと、変わるのは木の右端の道 (根から右の子だけをたどった道) だけである。これをスタックに持っておき、新しい値より大きいものを取り除いてから、新しい頂点をつなぐ。取り除くのは 1 つの頂点につき 1 回だけなので、全部で O(N) になる。

## 疑似コード
init|S を空にする (S は木の右端の道)
loop|i = 0, 1, ..., N-1 の順に:
pop|    S の上の値が A[i] より大きい間: S から取り除く
left|    最後に取り除いた頂点を、i の左の子にする
right|    S が空でなければ: i を S の上の頂点の右の子にする
push|    S に i を積む
end|S のいちばん下が根

## 用語
ヒープの性質: 親の値は、子の値以下になっている。
同じ値があるとき: 左にある方を上にする (大きいものだけを取り除く)。

## 凡例
node active: 右端の道 (S の中)
node cur: いま加えた頂点
bar active: S の中の要素
bar cur: いま見ている要素
edge now: いまつないだ辺

## 問題
- [Library Checker - Cartesian Tree](https://judge.yosupo.jp/problem/cartesian_tree) そのまま
- [AGC005 B - Minimum Sum](https://atcoder.jp/contests/agc005/tasks/agc005_b) 最小値になる区間の数を数える

## 実装
Input: parseArray min 1, max 14, lo 0, hi 99. inputHelp: 数列を空白で区切って書く (0〜99 の整数、14 個まで)。
Presets: 基本の例 (5 2 7 4 8 1 6 3 9); 小さい順 (1 2 3 4 5 6); 大きい順 (6 5 4 3 2 1); 同じ値を含む (3 1 4 1 5 1 2).
Random: 9 values 0..30.
Keep parent[] (-1 = none), S.
Views: tree 'Cartesian 木' (one node per element that was already read, in index order, label = A[i], sub = `[${i}]`, parent index as is; 'active' if in S, plus 'cur' for i; edgeState 'now' for edges made or changed in this step; before the first element give one node { parent: -1, label: '?' }). Because children are drawn in index order the left child is on the left. bars '数列 A' (value v, label = index; 'active' if in S, 'cur' for i); list 'S (右が上)' (the values).
Steps: first at [init] `S は空。`; per i one step after the change with at = [loop, push] plus [pop, left] if something was popped, plus [right] if S was not empty after the pops: `A[${i}] = ${x}。` followed by `${popped values joined with ', '} を取り除き、最後の ${y} を左の子にする。` if popped, followed by `${top value} の右の子になる。` if S was not empty, or `いまの根になる。` if it was empty; last at [end] `木ができた。根は A[${root}] = ${x}。`
Result: the array parent (-1 for the root).

## 愚直解
input: an array of integers. Result: the array of parents of the Cartesian tree: recursive function on [l, r): the root is the leftmost position of the minimum; its parent is given; recurse into both sides. Parent of the whole root is -1.
