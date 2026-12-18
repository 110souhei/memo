title: 流量に下限がある最大流
lead: 下限の分を先に流したことにして、各頂点の過不足を補助の頂点 S, T からの最大流で埋める。埋めきれたら、残りを流す。
source: Graph/flow-with-lower-bounds.hpp
complexity: 最大流 2 回

## 定義
有向グラフの各辺に流量の下限 lo と上限 hi がある。s と t 以外の全部の頂点で入る量と出る量が等しく、どの辺の流量も lo 以上 hi 以下になる流れのうち、s から t への流量が最大のものを求める。そのような流れがないこともある。

辺 u → v には必ず lo だけ流れるので、先に流したことにして、残りの容量を hi − lo とする。すると v には lo だけ余り、u には lo だけ足りない。この過不足を、補助の頂点 S, T を使って直す。余っている頂点へ S から、足りない頂点から T へ、過不足の分の容量の辺を張る。s と t では入る量と出る量が違ってよいので、s と t の間には両向きに容量 ∞ の辺を張る。

S から T への最大流で S から出る辺が全部いっぱいになれば、条件を満たす流れがある。そうでなければ、ない。流れがあれば、補助の辺を取り除き、残りの容量で s から t へ流せるだけ流すと、最大になる。

## 疑似コード
lower|辺 u → v [lo, hi]: 容量を hi − lo にし、v の過不足に lo を足し、u の過不足から lo を引く
super|過不足が正の v へ S → v、負の v から v → T を張る。s と t の間に両向きの容量 ∞ の辺を張る
feas|S から T へ流せるだけ流す
judge|S から出る辺にすき間があれば、条件を満たす流れはない
more|補助の辺を取り除き、残りの容量で s から t へ流せるだけ流す
end|各辺の流量は lo + 流した量

## 用語
過不足: 下限の分だけ流したときの、頂点に入る量 − 出る量。

## 凡例
edge use: 流れている辺
edge now: いま流した道
edge alt: 補助の辺
edge skip: 使い終わった補助の辺
node active: 道の頂点
cell active: いま変わった値

## 問題
- [ABC285 G - Tatami](https://atcoder.jp/contests/abc285/tasks/abc285_g) 必ず使うマスの辺に下限 1 を付けて、流れがあるかを調べる
- [ABC354 G - Select Strings](https://atcoder.jp/contests/abc354/tasks/abc354_g) 頂点の重みを下限にした最小流で、重みつきの最大反鎖を求める

## 実装
Input text: first line "N M s t" (2 <= N <= 5, 1 <= M <= 7, s != t), then M lines "u v lo hi" (directed, u != v, 0 <= lo <= hi <= 4). Write the parser yourself with Viz.fail: 1 行目に「N M s t」を書いてください (N は 2〜5、M は 1〜7) / s と t は 0〜${N - 1} の違う頂点にしてください / 辺は「u v 下限 上限」の形で ${M} 行書いてください / 頂点は 0〜${N - 1}、自己ループはなし、0 ≦ 下限 ≦ 上限 ≦ 4 にしてください. parse returns { n, s, t, edges: [{ u, v, lo, hi }] }. inputHelp: 1 行目に「頂点数 辺数 s t」、続けて有向辺「u v 下限 上限」を 1 行ずつ (0-indexed、5 頂点、7 辺まで、上限は 4 以下)。
Presets (pos has n + 2 entries: the vertices, then S, T): 基本の例 (4 5 0 3 / 0 1 1 4 / 0 2 0 3 / 1 2 2 3 / 1 3 0 2 / 2 3 1 4, pos [[80,220],[240,110],[370,330],[640,220],[640,45],[80,395]]); 流れがない (3 2 0 2 / 0 1 0 1 / 1 2 2 3, pos [[100,220],[340,220],[600,220],[480,50],[200,390]]); 下限がじゃまをする (4 5 0 3 / 0 1 0 2 / 1 2 2 2 / 2 3 0 2 / 0 2 0 1 / 1 3 0 1, pos [[80,220],[240,110],[370,330],[640,220],[640,45],[80,395]]).
Random: n = 4, m = 6 random directed edges without self-loops, hi 1..4, lo = 0 with probability 1/2, otherwise random 0..min(hi, 2); s = 0, t = 3.
Vertices n = S, n + 1 = T. Arcs: the M original edges (capacity hi - lo, flow y), then the auxiliary arcs: S → v (capacity ex[v]) for ex[v] > 0 and v → T (capacity -ex[v]) for ex[v] < 0 in vertex order, then t → s and s → t (capacity 99 as infinity). Max flow: BFS augmenting paths; from a vertex try the arcs in index order, first forward (cap > y), then backward (y > 0). In phase 2 only the original arcs may be used. value = (flow out of s) - (flow into s), computed from the original edges with the flows lo + y.
Views: graph 'グラフ' (directed; n + 2 nodes: label = the index, for s `s=${s}` and for t `t=${t}`, then 'S', 'T'; nodes of the augmenting path 'active' in a path step; original edges with label `${lo + y} [${lo},${hi}]` (before the lower step of an edge: `[${lo},${hi}]`), state 'use' if lo + y > 0 (after its lower step); auxiliary edges appear from the super step on with label `${y}/${cap}` (`${y}/∞` for the two between s and t) and state 'alt', from the first step of phase 2 on 'skip'; the arcs of the augmenting path also 'now'); table '頂点の過不足' (head 0..n-1, row 過不足: the values ex (0 at the start), cells changed in this step 'active'); list '流量' (empty before phase 1 is finished and if there is no flow; then one item: value).
Steps: first at [] `s = ${s}、t = ${t}。どの辺にも下限と上限がある。`; per edge at [lower] `辺 ${u} → ${v}: 必ず ${lo} 流れる。残りの容量は ${hi - lo}。` and, if lo > 0, in addition `${v} に ${lo} 余り、${u} に ${lo} 足りない。`; at [super] `S から余りのある頂点へ、足りない頂点から T へ辺を張る。${s} と ${t} の間にも、両向きに容量 ∞ の辺を張る。`; per path at [feas] `道 ${names joined with ' → '} に ${f} 流す。` (names: S, T or the index); at [judge] if every arc out of S is full `S から出る辺が全部いっぱいになった。条件を満たす流れがあり、流量は ${value}。`, otherwise `S から出る辺にすき間が残った。条件を満たす流れはない。` (this is then the last step); per path of phase 2 at [more] `補助の辺を使わずに、道 ${names joined with ' → '} に ${f} 流す。流量は ${value}。`; last at [more, end] `${s} から ${t} への道はもうない。最大の流量は ${value}。`
Result: the maximum value (an integer), or the string 'なし' if there is no flow.

## 愚直解
input: { n, s, t, edges: [{ u, v, lo, hi }] }. Enumerate all integer flow vectors with lo <= f <= hi by recursion over the edges; at the end check that for every vertex except s and t the inflow equals the outflow; value = (flow out of s) - (flow into s); take the maximum. Result: the maximum value (an integer), or the string 'なし' if no flow vector satisfies the conditions.
