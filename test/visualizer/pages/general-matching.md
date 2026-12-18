title: 一般グラフの最大マッチング (Edmonds の花)
lead: 奇閉路があると、増加路の探索が行き詰まる。奇閉路 (花) を 1 つの頂点に縮めて、探索を続ける。
source: Graph/general-matching.hpp
complexity: O(V^3 + VE)

## 定義
無向グラフから、端点を共有しない辺をできるだけ多く選ぶ。選んだ辺の集合をマッチング、その最大のものを最大マッチングという。

マッチしていない頂点から始めて、「選んでいない辺」と「選んだ辺」を交互に通り、別のマッチしていない頂点で終わる道を増加路という。増加路の辺の選び方を入れ替えると、マッチングが 1 本増える。増加路がなくなれば最大である。

始点 r から BFS で交互に進み、r から偶数本目の頂点を偶、奇数本目の頂点を奇とする。二部グラフならこれだけで増加路が見つかる。一般のグラフでは、偶の頂点どうしを結ぶ辺が見つかると、奇閉路ができる。これを花という。花の頂点は、右回りか左回りかを選べば、どれも r から偶数本で着ける。そこで花の頂点を全部偶にし、根元の 1 頂点に縮めたものとして探索を続ける。

## 疑似コード
root|マッチしていない頂点 r ごとに: r を偶として BFS を始める
grow|  偶の v から、まだ見ていない u へ (u の相手は w): u を奇、w を偶にする
flower|  偶の v から、別の花に属する偶の u へ: 奇閉路 (花) を根元に縮め、花の頂点を全部偶にする
augment|  偶の v から、マッチしていない u へ: 増加路の辺を入れ替える (マッチングが 1 本増える)
fail|  どれもなくなれば、r から始まる増加路はない
end|全部の頂点を調べたら、最大マッチング

## 用語
増加路: マッチしていない 2 頂点を、選んでいない辺と選んだ辺を交互に通って結ぶ道。
花: 偶の頂点どうしの辺でできる、頂点が奇数個の閉路。
根元: 花の中で、始点 r に一番近い頂点。

## 凡例
node active: 偶の頂点
node range: 奇の頂点
node cur: いま見ている v と u
edge done: マッチングの辺
edge use: BFS で通った辺
edge now: いま見ている辺 / 増加路

## 問題
- [Library Checker - Matching on General Graph](https://judge.yosupo.jp/problem/general_matching) 最大マッチングの組を出力する

## 実装
Input: Viz.parseGraph(text, { maxN: 10, maxM: 16 }) (undirected, no self-loops). parse returns { n, edges }. inputHelp: 1 行目に「頂点数 辺数」、続けて無向辺「u v」を 1 行ずつ (0-indexed、10 頂点、16 辺まで)。
Presets: 基本の例 (8 9 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0 / 0 5 / 5 6 / 6 7 / 5 7, pos [[300,220],[230,100],[90,140],[90,300],[230,340],[430,220],[580,110],[580,330]]); 三角形が 2 つ (6 7 / 0 1 / 0 2 / 1 2 / 2 3 / 3 4 / 3 5 / 4 5, pos [[110,110],[110,330],[270,220],[450,220],[610,110],[610,330]]); 奇閉路だけ (5 5 / 0 1 / 1 2 / 2 3 / 3 4 / 4 0); 二部グラフ (6 5 / 0 3 / 0 4 / 1 3 / 2 4 / 2 5, pos [[180,80],[180,220],[180,360],[540,80],[540,220],[540,360]]).
Random: Viz.randomGraph({ n: 8, m: 11, simple: true }).
Algorithm (Edmonds, the usual O(V^3) version with base[]; no greedy start). adj[v] = neighbors in the order of the edge indices. match[] = -1 at first. For r = 0..n-1 with match[r] = -1:
  par[] = -1, base[v] = v, even[] = false; even[r] = true; queue = [r].
  while the queue is not empty and no augmenting path was found: v = queue.shift(); for u of adj[v]:
    if base[v] = base[u] or match[v] = u: skip.
    if u = r, or match[u] != -1 and par[match[u]] != -1: (u is even) FLOWER: b = lca(v, u); mark = set of bases; markPath(v, b, u); markPath(u, b, v); for every vertex i with mark[base[i]]: base[i] = b, and if not even[i]: even[i] = true and push i to the queue.
    else if par[u] = -1: par[u] = v; if match[u] = -1: AUGMENT from u, stop; otherwise even[match[u]] = true, push match[u] (GROW).
  lca(a, b): walk from a: a = base[a], mark a, stop if match[a] = -1, a = par[match[a]]; then walk from b: b = base[b], if marked return b, b = par[match[b]].
  markPath(v, b, child): while base[v] != b: mark[base[v]] = mark[base[match[v]]] = true; par[v] = child; child = match[v]; v = par[match[v]].
  augment(u): while u != -1: pv = par[u], next = match[pv]; match[u] = pv; match[pv] = u; u = next.
A vertex u is odd if par[u] != -1 and not even[u]. Edges that were used in the BFS (grow or flower edges and the matching edges to the new even vertices) are kept in a set, cleared for every r.
Views: graph 'グラフ' (undirected; nodes: even 'active', odd 'range', v and u of the step also 'cur', sub = `花${base[v]}` if base[v] != v or another vertex has base v, otherwise null; edges: matching edges 'done', used BFS edges that are not in the matching 'use', the current edge also 'now'; in the augment step all edges of the augmenting path also 'now' with the matching already exchanged; only one edge of parallel edges is marked); table '頂点の状態' (head 0..n-1, rows 相手 (match, null if none), 偶奇 ('偶', '奇' or null), 花の根元 (base[v] during a search, null otherwise)); list 'マッチング' (items `${u}-${v}` with u < v, sorted by u).
All search data (even, odd, base, used edges) is cleared before the root step of the next r and before the last step.
Steps: per r at [root] `頂点 ${r} は相手がいない。ここから BFS を始める。`; at [grow] `辺 ${v}-${u}: ${u} を奇、相手の ${w} を偶にする。`; at [flower] `辺 ${v}-${u} は偶どうし。花 ${all vertices i with base[i] = b, ascending, joined with ', '} を根元 ${b} に縮める。`; at [augment] (after the exchange) `辺 ${v}-${u}: ${u} は相手がいない。増加路 ${path from r to u joined with ' → '} の辺を入れ替えて、マッチングは ${k} 本。`; at [fail] `頂点 ${r} から始まる増加路はない。`; last at [end] `最大マッチングは ${k} 本。`
The path of the augment step: collected before the exchange by following u, par[u], match[par[u]], ... until r, then reversed.
Result: { size: k, match: the array match }.

## 愚直解
input: { n, edges: [{ u, v }] } (undirected), module.exports = (input, result). best = the size of a maximum matching by a recursion over the edges with a bitmask of used vertices (memo by mask over the lowest unused vertex: skip it or match it with a neighbor). Check (return a string with the reason if it fails, otherwise result itself): result.size = best; result.match has length n; for every v with match[v] != -1: match[match[v]] = v and v-match[v] is an edge; the number of matched vertices is 2 * size.
