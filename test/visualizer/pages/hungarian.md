title: ハンガリアン法 (割当問題)
lead: N 人に N 個の仕事を 1 つずつ割り当てる費用の最小値を、ポテンシャルを調整しながら 1 人ずつ加えて求める。
source: Graph/hungarian.hpp
complexity: O(N^3)

## 定義
N × N の費用の表 a[i][j] (人 i が仕事 j をする費用) がある。各人に別々の仕事を 1 つずつ割り当て、費用の合計を最小にする問題を割当問題という。

人ごとの値 u[i] と仕事ごとの値 v[j] (ポテンシャル) を、どのマスでも a[i][j] - u[i] - v[j] ≥ 0 になるように持つ。この値が 0 のマスを「タイトなマス」と呼ぶ。人を 1 人ずつ加え、タイトなマスだけを通って空いている仕事まで割り当てを付け替える道を探す。道がなければ、届いた人の u を δ 増やし、届いた仕事の v を δ 減らして、新しいタイトなマスを作る。全員を割り当てたとき、タイトなマスだけを使っているので、合計は最小になる。

## 疑似コード
init|u ← 0, v ← 0, どの仕事も空き
row|人 i を 1 人ずつ加える: 届いた人 ← {i}
scan|    届いた人から、まだ届いていない仕事 j への a - u - v の最小値 minv[j] を更新する
delta|    最小の minv を δ とし、届いた人の u を δ 増やし、届いた仕事の v を δ 減らす
reach|    その仕事 j が空いていれば道ができた。埋まっていれば、j の人も届いた人にする
aug|    道に沿って割り当てを付け替える
end|費用の合計 = 割り当てたマスの a の和

## 用語
ポテンシャル: 人ごとの u[i] と仕事ごとの v[j]。a[i][j] - u[i] - v[j] ≥ 0 を保つ。
タイトなマス: a[i][j] - u[i] - v[j] = 0 のマス。

## 凡例
cell done: 割り当てたマス
cell active: 届いた人の行
cell cur: いまタイトになったマス

## 問題
- [Library Checker - Assignment Problem](https://judge.yosupo.jp/problem/assignment) このページと同じ問題
- [ABC373 G - No Cross Matching](https://atcoder.jp/contests/abc373/tasks/abc373_g) 距離の和が最小の割当では、どの線分も交差しない

## 実装
Input text: first line N (2..5), then N lines of N integers 0..20. Write the parser yourself with Viz.fail: 1 行目に人数 N (2〜5) を書いてください / ${line} 行目には 0〜20 の整数を ${N} 個書いてください / 表は ${N} 行書いてください. parse returns { n, a }. inputHelp: 1 行目に人数 N (5 まで)、続けて N 行に費用を N 個ずつ (i 行目の j 個目が、人 i が仕事 j をする費用、0〜20)。
Presets: 基本の例 (3 / 4 1 3 / 2 0 5 / 3 2 2); 4 人 (4 / 9 2 7 8 / 6 4 3 7 / 5 8 1 8 / 7 6 9 4); 付け替えが要る (3 / 1 2 9 / 1 9 9 / 9 9 1).
Random: N = 4, values 0..9.
Algorithm: the classic O(N^3) e-maxx version with 1-indexed arrays u[0..N], v[0..N], p[0..N] (p[j] = person of job j, 0 = free), way[0..N]. For i = 1..N: p[0] = i, j0 = 0, minv[] = Infinity, used[] = false; do { used[j0] = true; i0 = p[j0]; delta = Infinity; for j = 1..N with !used[j]: cur = a[i0 - 1][j - 1] - u[i0] - v[j]; if cur < minv[j] then minv[j] = cur, way[j] = j0; if minv[j] < delta then delta = minv[j], j1 = j; for j = 0..N: if used[j] then u[p[j]] += delta, v[j] -= delta else minv[j] -= delta; j0 = j1 } while (p[j0] != 0); do { j1 = way[j0]; p[j0] = p[j1]; j0 = j1 } while (j0 != 0). Persons and jobs are shown 0-indexed (subtract 1).
Views: main table 'a[i][j] - u[i] - v[j]' (head `仕事 ${j}`, rows `人 ${i}`, cells = the reduced cost with the current u and v; the cell of every assigned pair 'done', the cells of the rows of the reached persons (used jobs' persons and i) 'active', the cell (p[way[j1]], j1) that became tight in this step 'cur'); table 'ポテンシャル' (head 0..N-1, rows 'u (人)' and 'v (仕事)'); list '割り当て' (items `人 ${i} → 仕事 ${j}` for the assigned persons).
Steps: first at [init] `u も v も 0。まだ誰も割り当てていない。`; per person at [row] `人 ${i} を加える。`; per iteration of the inner loop at [scan, delta, reach] `δ = ${delta}。人 ${r} と仕事 ${j} のマスがタイトになった。` followed by `仕事 ${j} は空いているので、道ができた。` or `仕事 ${j} は人 ${q} が使っているので、人 ${q} も届いた人にする。`; after the path at [aug] `道に沿って割り当てを付け替える。`; last at [end] `費用の合計は ${total}。`
Result: the minimum total cost.

## 愚直解
input: { n, a }. Try all permutations of the jobs; result: the minimum of Σ a[i][perm[i]].
