# 最大流 (Dinic)

コード: [`Graph/max-flow.hpp`](../../Graph/max-flow.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice D - Maxflow](https://atcoder.jp/contests/practice2/tasks/practice2_d) (`edges()` で流し方を復元する)
- [ ] [ABC010 D - 浮気予防](https://atcoder.jp/contests/abc010/tasks/abc010_4) (最小カット)
- [ ] [ABC205 F - Grid and Tokens](https://atcoder.jp/contests/abc205/tasks/abc205_f)
- [ ] [ABC239 G - Builder Takahashi](https://atcoder.jp/contests/abc239/tasks/abc239_g) (頂点を 2 つに分けて最小カット、`min_cut` で復元)
- [ ] [ABC317 G - Rearranging](https://atcoder.jp/contests/abc317/tasks/abc317_g) (二部マッチングを繰り返す)

## 説明

Dinic 法で有向グラフの s-t 最大流を求める。流したあとの各辺の流量と、最小カット (s 側の頂点集合) も取り出せる。

容量付きの辺と逆辺は自分で持つが、`Graph<T>` からも作れる (そのため `Graph/graph-template.hpp` に依存する)。

## 使い方

- `MaxFlow<Cap> mf(n)`: 頂点数 n。Cap は容量の型 (`int` か `ll`)。
- `MaxFlow<Cap> mf(G)`: `Graph<T>` の各辺を、cost を容量とする有向辺として張る。`add_edge` (無向辺) は両向きに容量 cost の辺になる。辺番号は「頂点 0 の隣接リスト順、頂点 1 の…」の順。
- `mf.add_edge(from, to, cap)`: from → to に容量 cap の辺を張り、辺番号 (0, 1, 2, ... と追加順) を返す。無向辺は向きを変えて 2 本張る。
- `mf.flow(s, t)`: s から t へ流せるだけ流し、流した量を返す。
- `mf.flow(s, t, limit)`: 流す量の上限を limit にする。続けて `flow` を呼ぶと、今の流れに追加で流す。
- `mf.get_edge(i)`: i 番目の辺の `{from, to, cap, flow}`。`mf.edges()` で全部。
- `mf.min_cut(s)`: 最大まで流したあとに呼ぶと、最小カットの s 側の頂点が true の `vector<bool>` を返す (残余グラフで s から行ける頂点)。

計算量は O(V^2 E) だが、実際はもっと速い。容量がすべて 1 なら O(E min(V^{2/3}, E^{1/2}))、二部マッチングなら O(E √V)。

```cpp
// 二部マッチング: 左 0..L-1, 右 0..R-1
MaxFlow<int> mf(L + R + 2);
int s = L + R, t = s + 1;
rep(i, L) mf.add_edge(s, i, 1);
rep(j, R) mf.add_edge(L + j, t, 1);
for (auto [a, b] : pairs) mf.add_edge(a, L + b, 1);
int ans = mf.flow(s, t);
```

## 注意

- s != t であること。s == t だと limit (省略時は Cap の最大値) を返してしまう。
- 容量は非負の整数。`double` には対応していない (誤差の扱いがない)。
- 流量の合計が Cap に収まること。容量の和が int を超えそうなら `ll` にする。
- DFS は再帰で、深さは s から t への最短路の長さ (最大で頂点数) になる。AtCoder ではスタックが大きいので 10^5 頂点のパスでも大丈夫だが、手元の Windows で試すときは `-Wl,--stack,268435456` を付ける。
- 最小費用流は入っていない。

## テスト

[`test/max-flow/`](../../test/max-flow/) にジェネレータ・解答・愚直解がある。愚直解は s を含み t を含まない頂点集合を全部試して最小カットを求める。解答側では、上限付きで流してから追加で流す動き、各辺の流量 (容量制約と流量保存)、`min_cut` のカット容量が最大流と一致することも確かめている。自己ループ・多重辺・容量 0・10^12 規模の容量を含む。
