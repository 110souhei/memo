title: 両端優先度付きキュー (区間ヒープ)
lead: 値を 2 個ずつ組にして、組を区間 [lo, hi] とみなした二分ヒープに並べる。親の区間が子の区間を含むので、根の組が最小と最大になる。
source: DataStructure/double-ended-priority-queue.hpp
complexity: 追加・取り出しとも O(log N)

## 定義
値の追加、最小値の取り出し、最大値の取り出しのすべてを O(log N) で行う。

配列を 2 個ずつの組 (lo, hi) (lo ≤ hi) に分け、組を完全二分木に並べる。最後の組だけは 1 個でもよい。どの組も、親の区間 [lo, hi] に含まれるようにする (区間ヒープ)。すると lo だけを見れば最小ヒープ、hi だけを見れば最大ヒープになっていて、根の lo が最小、根の hi が最大。追加は最後の組に入れて、親の lo より小さければ lo の側を、親の hi より大きければ hi の側を上へ交換していく。取り出しは、最後の値を根に移して、lo (または hi) の側を下へ交換していく。

## 疑似コード
push|push(x): 最後の組に x を入れる。組の中で lo > hi なら入れ替える
upmin|  親の lo より小さい間、親の lo と交換して上る
upmax|  親の hi より大きい間、親の hi と交換して上る
popmin|popmin: 根の lo を取り出し、最後の値を根の lo に置く
downmin|  子の lo の小さい方より大きい間、交換して下りる (組の中で lo > hi なら入れ替える)
popmax|popmax: 根の hi を取り出し、最後の値を根の hi に置く
downmax|  子の hi の大きい方より小さい間、交換して下りる (組の中で lo > hi なら入れ替える)

## 用語
区間ヒープ: 各頂点が区間 [lo, hi] を持ち、親の区間が子の区間を含むように並べた二分木。

## 凡例
node cur: いま見ている組
node active: 値が変わった組
cell active: 値が変わった位置

## 問題
- [Library Checker - Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) このページと同じ操作
- [ARC147 A - Max Mod Min](https://atcoder.jp/contests/arc147/tasks/arc147_a) 最大値と最小値をくり返し取り出す

## 実装
Input: Viz.parseQueries(text, { forms: ['push x', 'popmin', 'popmax'], maxQ: 14 }) (no array line); 0 ≦ x ≦ 99 ('x は 0〜99 にしてください'); a pop on an empty queue fails ('空のときは取り出せません'); at most 10 values at once ('同時に入れておけるのは 10 個まで'). parse returns the array of queries. inputHelp: 「push x」(x を入れる)、「popmin」(最小を取り出す)、「popmax」(最大を取り出す) を 1 行ずつ (x は 0〜99、14 個まで)。
Presets: 基本の例 (push 50 / push 20 / push 80 / push 10 / push 60 / push 90 / push 30 / popmin / popmax / popmin / push 5 / popmax); 同じ値 (push 4 / push 4 / push 4 / popmin / popmax / push 1 / popmin); 増えていく (push 1 / push 2 / push 3 / push 4 / push 5 / push 6 / push 7 / popmax / popmax / popmin).
Random: 12 valid queries: push (x 0..99) when empty, or with probability 0.6 while fewer than 10 values; otherwise popmin or popmax.
Array a[0..size-1]; pair k = (a[2k], a[2k + 1]) (the last pair may hold only a[2k]); the parent of pair k > 0 is floor((k - 1) / 2), its children are 2k + 1 and 2k + 2. In a pair with one value, that value is both lo and hi.
push(x): append; k = the pair of the new position. If the pair has two values and lo > hi, swap them. Then if k > 0: if lo(k) < lo(parent), bubble lo up (swap with the parent's lo while smaller); else if hi(k) > hi(parent), bubble hi up (swap with the parent's hi, i.e. a[2p + 1], while larger).
popmin: the answer is a[0]; remove the last value; if a[0] was not the last position, put that value at a[0]. Then, and after every swap into a pair below, if that pair has two values and lo > hi, swap them at once. Sift down from k = 0: c = the existing child pair with the smaller lo; if c exists and lo(c) < a[2k]: swap a[2k] with lo(c) (then the in-pair check on c), k = c, repeat; else stop.
popmax: the answer is a[1] if size >= 2, else a[0]; remove the last value; if the answer's position was not the last position, put that value there (at a[1]). Then, and after every swap into a pair below, if that pair has two values and lo > hi, swap them at once. Sift down from k = 0: c = the existing child pair with the larger hi (the only value of a single-value pair); if hi(c) > hi(k): swap them (then the in-pair check on c), k = c, repeat; else stop.
Views: tree '区間ヒープ' (one node per pair k, parent floor((k - 1) / 2) or -1; label = `${lo}-${hi}`, or `${x}` for a single value; 'cur' for the pair of this step, 'active' for the pairs whose values changed in this step); table '配列' (head 0..9, cells a[0..size-1], null beyond; the cells changed in this step 'active'); list '取り出した値' (state done).
Steps: per push at [push] `push ${x}: 組 ${k} に入れる。` (append `組の中で ${a} > ${b} なので入れ替える。` when the pair was swapped); per bubble swap at [upmin] `${v} < 親の lo ${p} なので交換する。` or at [upmax] `${v} > 親の hi ${p} なので交換する。`; per popmin at [popmin] `popmin: 最小は ${x}。最後の値 ${y} を根の lo に置く。` (if the answer was at the last position instead `popmin: 最小は ${x}。最後の値だったので、そのまま取り除く。`); per sift swap at [downmin] `子の lo ${c} < ${v} なので交換する。`; per popmax at [popmax] `popmax: 最大は ${x}。最後の値 ${y} を根の hi に置く。` (or `popmax: 最大は ${x}。最後の値だったので、そのまま取り除く。`); per sift swap at [downmax] `子の hi ${c} > ${v} なので交換する。`; in popmin, popmax, downmin and downmax steps append `組の中で ${a} > ${b} なので入れ替える。` when the in-pair check swapped; last at [] `全部の操作が終わった。`
Result: the array of the popped values.

## 愚直解
input: { queries: [{ kind, args }] }. Keep a plain array; push appends; popmin removes and returns the smallest value, popmax the largest. Result: the popped values in order.
