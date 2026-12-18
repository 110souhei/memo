title: 併合できるヒープ (Leftist Heap)
lead: 2 つのヒープを、右側の道に沿ってつなぎ、左右が偏ったら入れ替えるだけで O(log N) で併合する。
source: DataStructure/meldable-heap.hpp
complexity: 追加・取り出し・併合とも O(log N)

## 定義
最小ヒープを二分木で表し、各頂点に rank (右の子をたどって空に着くまでの頂点数) を持たせる。どの頂点でも「左の子の rank ≥ 右の子の rank」を保つと、根から右へたどる道の長さは O(log N) になる。これを Leftist Heap という。

2 つのヒープの併合 meld(a, b) は、根の値が小さい方を根にし、その右の子ともう一方のヒープを併合する。戻るときに左右の rank が逆になっていたら左右の子を入れ替える。右の道だけを下るので O(log N) で済む。追加は「頂点 1 個のヒープとの併合」、最小値の取り出しは「根を取り除き、左右の子を併合」で書ける。

## 疑似コード
meld|meld(a, b): どちらかが空なら、もう一方を返す
root|    根の値が小さい方を a にする
right|    a の右の子 ← meld(a の右の子, b)
swap|    a の左の子の rank < 右の子の rank なら、左右を入れ替える
rank|    a の rank ← 右の子の rank + 1
push|push(h, x): meld(h, 頂点 x だけのヒープ)
pop|pop(h): 根を取り出し、meld(左の子, 右の子)

## 用語
rank: 右の子をたどって空に着くまでの頂点数。空のヒープは 0。

## 凡例
node done: ヒープの根 (色はヒープごと)
node active: いま併合している道の頂点
node cur: いまの頂点
node off: 取り出す根

## 問題
- [AOJ ALDS1_9_C - Priority Queue](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=ALDS1_9_C) 追加と取り出しだけ (最大値なので符号を反転する)
- [APC001 D - Forest](https://atcoder.jp/contests/apc001/tasks/apc001_d) 連結成分ごとのヒープを併合する

## 実装
Input: Viz.parseQueries(text, { forms: ['push h x', 'pop h', 'meld a b'], maxQ: 10 }); h, a, b in 0..2 else Viz.fail('ヒープの番号は 0〜2 にしてください'), a != b else Viz.fail('違う 2 つのヒープを併合してください'), x in 0..99 else Viz.fail('x は 0〜99 にしてください'); pop of an empty heap: Viz.fail('空のヒープからは取り出せません') (simulate the sizes in parse). parse returns queries. inputHelp: ヒープは 0, 1, 2 の 3 つ。「push h x」(ヒープ h に x を入れる)、「pop h」(ヒープ h の最小値を取り出す)、「meld a b」(ヒープ b を a に併合する) を 1 行ずつ。
Presets: 基本の例 (push 0 5 / push 0 3 / push 0 8 / push 1 4 / push 1 1 / push 1 7 / meld 0 1 / pop 0 / pop 0); 右に偏る (push 0 1 / push 0 2 / push 0 3 / push 0 4 / push 0 5 / pop 0); 3 つを併合 (push 0 6 / push 1 2 / push 2 9 / push 2 4 / meld 1 2 / meld 0 1 / pop 0 / pop 0).
Random: 8 queries: mostly push h x (x 0..30), sometimes pop (only when that heap is not empty) or meld.
meld is recursive as in the pseudo-code; when the values are equal, a stays the root.
Views: tree 'ヒープ (下の数字は rank)' (a forest of all live nodes; label = value, sub = rank; the roots of the heaps 'done' with group = heap number; the nodes on the current meld path 'active', plus 'cur' for the node of this step); list 'ヒープの最小値' (three items `ヒープ ${h}: ${min or '空'}`); list '取り出した値' (state done).
Steps: per push at [push] `push ${h} ${x}: 頂点 ${x} だけのヒープと併合する。`; per pop at [pop] `pop ${h}: 根の ${x} を取り出し、左右の子を併合する。`; per meld query at [meld] `meld ${a} ${b}: ヒープ ${b} をヒープ ${a} に併合する。`; inside meld: at [meld, root, right] `根 ${x} と根 ${y}: 小さい ${s} を根にして、その右の子と、もう一方を併合する。`; on an empty side at [meld] `片方が空なので、${v or '空'} をそのまま返す。`; when returning at [swap, rank] `頂点 ${v}: 左の rank ${l} < 右の rank ${r} なので左右を入れ替える。rank は ${k}。` or at [rank] `頂点 ${v}: 入れ替えはいらない。rank は ${k}。`; last at [] `全部の操作が終わった。`
Result: the array of the popped values.

## 愚直解
input: array of { kind, args }. Three arrays; push appends, pop removes and returns the minimum, meld a b moves all of b into a. Result: the popped values.
