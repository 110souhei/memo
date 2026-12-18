title: 2-SAT
lead: 「A または B」の形の条件を全部満たす真偽の割り当てを、強連結成分分解で見つける。
source: Graph/two-sat.hpp
complexity: O(N + M)

## 定義
N 個の変数 x1, ..., xN に真か偽を割り当てて、「A または B」(A, B は変数かその否定) という形の条件を M 個すべて満たせるかを判定し、できるなら割り当てを 1 つ求める問題。

「A または B」は、「A でなければ B」かつ「B でなければ A」と同じである。そこで、変数とその否定を合わせて 2N 個の頂点を作り、「ならば」を辺で表す。同じ強連結成分の頂点は、真偽が必ずそろう。x と「x でない」が同じ成分にあれば矛盾なので、解はない。

なければ、トポロジカル順で後ろにある成分の方を真にする。すると「真ならば偽」という辺ができず、すべての条件を満たす。

## 疑似コード
edge|各条件「A または B」について: 辺 ¬A → B と ¬B → A を張る
scc|強連結成分に分け、トポロジカル順に番号 comp をつける
bad|comp[x] = comp[¬x] となる x があれば: 解なし
set|なければ: comp[x] > comp[¬x] なら x は真、そうでなければ偽

## 用語
¬x: x の否定。x が真なら偽、偽なら真。
含意グラフ: 「ならば」を辺にしたグラフ。A → B の辺があれば、必ず ¬B → ¬A の辺もある。

## 凡例
node: まだ成分が決まっていない
node done: 成分が決まった頂点 (色は成分ごと)
node cur: 真にした頂点・ぶつかった頂点
edge now: いま張った辺

## 問題
- [ALPC H - Two SAT](https://atcoder.jp/contests/practice2/tasks/practice2_h) 旗の置き場所が 2 通り
- [Library Checker - 2 Sat](https://judge.yosupo.jp/problem/two_sat) そのまま

## 実装
Input text: first line "N M" (1 <= N <= 6, 1 <= M <= 12), then M lines "a b": a positive number i means x_i, a negative number -i means not x_i (1 <= |a|, |b| <= N). Write the parser in algo.js with Viz.fail: 1 行目は「変数の数 条件の数」を整数 2 つで書いてください / 変数は 1〜6 個、条件は 1〜12 個にしてください / ${line} 行目は「a b」を 0 でない整数 2 つで書いてください (絶対値は ${N} 以下) / 条件が ${count} 個あります (1 行目の数は ${M}). parse returns { n, clauses: [[a, b], ...] }. inputHelp: 1 行目に「変数の数 条件の数」、続けて「a b」を 1 行ずつ。3 は「x3 が真」、-3 は「x3 が偽」で、「1 -3」は「x1 または ¬x3」。
Presets: 解がある (4 5 / 1 2 / -1 3 / -2 -3 / 3 4 / -4 1); 解がない (2 4 / 1 2 / 1 -2 / -1 2 / -1 -2); 次々に決まる (4 5 / 1 1 / -1 2 / -2 3 / -3 -4 / 4 3).
Random: N 4, M 5..6, random signs.
Nodes of the graph: index i - 1 for x_i (label `x${i}`), index N + i - 1 for its negation (label `¬x${i}`); pos: x_i at [90 + (i - 1) * 108, 110], the negation at [90 + (i - 1) * 108, 330]. In messages write literals as these labels.
Views: graph '含意グラフ' (directed; edges appear when their clause is processed: pass only the edges added so far; state 'now' for the edges added in this step; node 'done' with group = comp % 8 from the step in which its component is found; 'cur' in the set step on the literal made true, in the bad step on both literals); table '割り当て' (head `x1`.., rows '成分 (x)', '成分 (¬x)', '値' (真 / 偽); null when unknown).
Components numbered in topological order (an edge between different components goes from the smaller to the larger number): e.g. Kosaraju with a second DFS in decreasing finishing order on the reversed graph, deterministic.
Steps: first at [] `変数は ${n} 個、条件は ${m} 個。`; per clause at [edge] `「${A} または ${B}」: ${notA} → ${B} と ${notB} → ${A} の辺を張る。`; per component in topological order at [scc] `成分 ${c}: ${labels joined with ', '}。`; at [bad] `${x} と ¬${x} が同じ成分 ${c} にあるので、解はない。` and finish with result null; otherwise per variable at [set] `${x}: 成分は ${c1}、¬${x} の成分は ${c2}。大きい方を真にするので、${x} は${真 or 偽}。`; last at [] `全部の条件を満たす割り当てが見つかった。`
Result: array of booleans, or null.

## 愚直解
(input, result). input: { n, clauses: [[a, b], ...] } (a > 0: variable a is true, a < 0: variable -a is false), result: array of n booleans or null. Try all 2^n assignments. If none satisfies all clauses the valid result is null. Otherwise result must be an array of n booleans that satisfies every clause.
