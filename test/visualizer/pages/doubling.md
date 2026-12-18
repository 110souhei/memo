title: ダブリング
lead: 「1 回進む」「2 回進む」「4 回進む」…の行き先を表にしておき、何回先でもすぐに求める。
source: Misc/doubling.hpp
complexity: 前計算 O(N log K), 1 回の質問 O(log K)

## 定義
どの頂点からも行き先が 1 つに決まっているとき、頂点 v から k 回進んだ先を求める。k が 10^18 のように大きくても、k を 2 進数で表して、2 のべき乗回の移動を組み合わせれば、log k 回で着く。

nxt[j][v] を、v から 2^j 回進んだ先とする。2^j 回進むのは、2^(j-1) 回を 2 回続けるのと同じなので、nxt[j][v] = nxt[j-1][nxt[j-1][v]] と、小さい j から順に作れる。

行き先だけでなく、通った頂点の重みの和や最小値も、同じように表にできる。

## 疑似コード
base|nxt[0][v] ← v の行き先
build|j = 1, 2, ... の順に: nxt[j][v] ← nxt[j-1][nxt[j-1][v]]
|
|進む(v, k):
bit1|    k の 2 進表示の桁 j が 1 なら: v ← nxt[j][v]
bit0|    桁 j が 0 なら: 何もしない
ret|    v が答え

## 用語
関数グラフ: どの頂点からも辺がちょうど 1 本出ているグラフ。進み続けると、必ず閉路に入る。
2 進表示: 13 = 1101 なので、13 回は 1 回 + 4 回 + 8 回に分けられる。

## 凡例
node cur: いまいる頂点
node range: 通ってきた頂点
node done: 答え
edge now: いまの移動の表の矢印
cell active: いま使ったマス

## 問題
- [ABC167 D - Teleporter](https://atcoder.jp/contests/abc167/tasks/abc167_d) そのまま
- [ABC241 E - Putting Candies](https://atcoder.jp/contests/abc241/tasks/abc241_e) 重みの和も表にする
- [ABC179 E - Sequence Sum](https://atcoder.jp/contests/abc179/tasks/abc179_e) 余りを頂点と見る

## 実装
Input: parseQueries forms ['go v k'], array { min 1, max 10, lo 0, hi 9 } (a[v] = the next vertex of v), maxQ 4. Check a[v] < n else Viz.fail(`行き先は 0 以上 ${n - 1} 以下にしてください`), v < n and v >= 0 else Viz.fail(`頂点の番号は 0 以上 ${n - 1} 以下にしてください`), 0 <= k <= 1000 else Viz.fail('k は 0〜1000 にしてください'). parse returns { a, queries }. inputHelp: 1 行目に頂点 0, 1, 2, ... の行き先を順に書く (10 頂点まで)。2 行目から「go v k」を 1 行ずつ (v から k 回進んだ先、k は 1000 まで)。
Presets: 基本の例 (3 0 1 4 5 6 3 2 / go 7 13 / go 2 1000); 1 つの輪 (1 2 3 4 5 6 0 / go 0 10 / go 3 365); 自分に戻る頂点 (1 2 2 1 3 / go 4 2 / go 0 9).
Random: n 8, next random 0..7, 2 queries with k 1..60.
LOG = number of binary digits of the largest k (at least 1).
Views: graph 'グラフ (行き先)' (directed; the edges v → a[v] with state '' (self-loops are allowed); plus, as the last edges, the jump of this step from the old to the new vertex with state 'now' and label `${2 ** j} 回` (only in a bit1 step); node 'done' for the answer in the ret step, 'range' for the start and the vertices visited after jumps in this query, plus 'cur' for the current vertex); table 'nxt[j][v] (2^j 回進んだ先)' (head = vertices, rows `j = ${j} (${2 ** j} 回)`, not computed rows null; the row just built or the cell used 'active'); list 'k の 2 進表示' (digits of k from the highest, the digit looked at 'cur'; empty outside queries); list '答え' (state done).
The graph always passes the same nodes; a jump from a vertex to itself is drawn as a self-loop.
Steps: first at [base] `1 回進んだ先は、行き先そのもの。`; per row j at [build] `2^${j} = ${2 ** j} 回進んだ先は、${2 ** (j - 1)} 回進んだ先から、さらに ${2 ** (j - 1)} 回進んだ先。`; per query and per digit j from the lowest at [bit1] `k = ${k} の桁 ${j} は 1。${old} から ${2 ** j} 回進んで ${v} へ。` or at [bit0] `k = ${k} の桁 ${j} は 0。進まない。` (for k = 0 no digit steps); at [ret] `${start} から ${k} 回進んだ先は ${v}。`; last at [] `全部の質問に答えた。`
Result: the array of the answers.

## 愚直解
input: { a: array (next vertex), queries: [{ kind: 'go', args: [v, k] }] }. Result: for every query the vertex after k single moves.
