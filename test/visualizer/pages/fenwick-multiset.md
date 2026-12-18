title: Fenwick 木の多重集合
lead: 値ごとの個数を Fenwick 木で持つと、「x より小さいものの個数」と「小さい方から k 番目」が O(log N) でわかる。
source: DataStructure/fenwick-multiset.hpp
complexity: 1 操作あたり O(log N)

## 定義
0 以上 N 未満の整数の多重集合 (同じ値を何個でも入れられる) について、追加、削除、「x より小さいものの個数」(rank)、「小さい方から k 番目」(kth、0 番目から) に答える。

値 x の個数 cnt[x] を Fenwick 木で持つ。bit[i] は、値 i − lowbit(i) から i − 1 までの個数の和である。rank(x) は cnt[0] + … + cnt[x − 1] なので、Fenwick 木の先頭からの和になる。

kth(k) は二分探索でも求まるが、Fenwick 木の形を使うと 1 回の降下で済む。位置 pos = 0 から始めて、幅 w = N/2, N/4, …, 1 の順に、区間 [pos, pos + w) の個数 bit[pos + w] を見る。それが k 以下なら、答えはその区間より右にあるので、k からその個数を引いて pos を w だけ進める。最後の pos が答えになる。

## 疑似コード
ins|insert(x): i = x + 1 から i += lowbit(i) で、bit[i] に 1 を足す
era|erase(x): x があれば、同じ場所から 1 を引く
rank|rank(x): i = x から i −= lowbit(i) で、bit[i] を足す
kth|kth(k): pos = 0。w = N/2, N/4, ..., 1 について:
go|  bit[pos + w] ≤ k なら k −= bit[pos + w]、pos += w
found|  最後の pos が答え

## 用語
lowbit(i): i の 2 進表記で一番下の 1 の位 (6 = 110 なら 2)。
多重集合: 同じ値を何個でも入れられる集合。

## 凡例
bar active: いま見ている区間の値
bar done: 見つかった値 / 追加した値
bar off: 答えではないとわかった値
cell active: いま読んだ / 書き換えた bit

## 問題
- [ARC033 C - データ構造](https://atcoder.jp/contests/arc033/tasks/arc033_3) k 番目に小さい値を取り出して消す
- [Library Checker - Ordered Set](https://judge.yosupo.jp/problem/ordered_set) 値が大きいので、先に全部読んで番号に直す

## 実装
Input: Viz.parseQueries(text, { forms: ['insert x', 'erase x', 'rank x', 'kth k'], maxQ: 14 }); Viz.fail('x は 0〜15 にしてください') for insert / erase / rank with x outside 0..15; Viz.fail('k は 0〜14 にしてください') for kth with k outside 0..14. parse returns the queries array. N = 16. inputHelp: 「insert x」「erase x」「rank x」「kth k」を 1 行ずつ (x は 0〜15、k は 0 から数える、14 行まで)。
Presets: 基本の例 (insert 3 / insert 9 / insert 3 / insert 12 / insert 6 / rank 9 / kth 2 / kth 4 / erase 3 / kth 1); 同じ値ばかり (insert 5 / insert 5 / insert 5 / kth 2 / rank 5 / rank 6 / kth 3); ない値を消す (insert 8 / erase 7 / erase 8 / kth 0).
Random: 6 random inserts, then 5 random operations of the 4 kinds (k in 0..5).
Views: bars '値ごとの個数' (16 bars, label = the value, v = cnt; in an insert / erase step bar x 'done'; in a rank step the bars covered by the read bit cells (0..x-1) 'active'; in a kth step the bars pos..pos+w-1 of the range that is compared 'active' and all bars already excluded 'off' (smaller than pos, or larger than the current upper limit); in a found step the bar of the answer 'done'); table 'bit' (head 1..16, row 'bit': the values; the cells changed in insert / erase, the cells read in rank, the cell compared in kth 'active'); list '答え' (one item per rank / kth query; also 'なし').
Steps: first at [] `空の多重集合から始める。`; insert: one step at [ins] `insert ${x}: bit[${list of i joined with '], bit['}] に 1 を足す。`; erase: one step at [era] `erase ${x}: bit[${...}] から 1 を引く。`, or if there is no x `erase ${x}: ${x} は入っていないので、何もしない。`; rank: one step at [rank] `rank ${x}: bit[${...}] を足して、${x} より小さいものは ${r} 個。` (for x = 0: `rank 0: 0 より小さいものは 0 個。`); kth: if k >= size one step at [kth] `kth ${k}: 全部で ${size} 個しかないので、答えはない。`; otherwise per w = 8, 4, 2, 1 one step at [kth, go] `kth ${k0}: 値 ${pos}〜${pos + w - 1} は ${c} 個。残りの k = ${k} ` followed by `以下なので右へ進む。` (c <= k) or `より多いので、この中にある。` (c > k); the message uses pos and k before the move; for w = 1 write `値 ${pos}` instead of the range; then at [found] `kth ${k0} の答えは ${pos}。`; last at [] `全部の操作が終わった。`
Result: the array of the answers of rank and kth (-1 for none).

## 愚直解
input: array of { kind, args: [x] }. Keep a plain array of values. insert pushes x; erase removes one x if it is there; rank = the number of values < x; kth k = element k (0-based) of the sorted values, -1 if k >= the size. Result: the answers of the rank and kth queries in order.
