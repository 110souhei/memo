# 流量の下限つき最大流

コード: [`Graph/flow-with-lower-bounds.hpp`](../../Graph/flow-with-lower-bounds.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC285 G - Tatami](https://atcoder.jp/contests/abc285/tasks/abc285_g) (市松に塗って s → 黒マス → 白マス → t。「2」のマスと s/t の間の辺を [1, 1]、「?」を [0, 1] にして `max_flow` が `nullopt` でないか見る)
- [ ] [ABC354 G - Select Strings](https://atcoder.jp/contests/abc354/tasks/abc354_g) (重み付き Dilworth。頂点を入口と出口に分けて [A_i, 大きい値] の辺、部分文字列の関係 (推移的なので比べられる組すべて) に辺を張り、`min_flow` が答え)
- [ ] [ABC237 Ex - Hakata](https://atcoder.jp/contests/abc237/tasks/abc237_h) (回文の部分文字列 (高々 |S| 種類) で上と同じく下限 1 にして `min_flow`)

yukicoder と Library Checker には、このライブラリだけで解けるものが見つからなかった (Library Checker の Minimum Cost b-flow は費用があるので対象外)。

## 説明

各辺に流量の下限 lo と上限 hi がある有向グラフで、次を求める。

- s-t 流: s, t 以外の頂点で流量保存する流れがあるか、あれば流量の最大と最小。流量は s から出る量 - s に入る量。
- 循環流: すべての頂点で流量保存する流れがあるか。
- b-flow: すべての頂点で 出る量 - 入る量 = b[v] となる流れがあるか。

流れがあれば、各辺に実際に流れる量も取り出せる。

flow = lo + y (0 <= y <= hi - lo) と置き換え、下限の分だけ各頂点に生じる過不足を超頂点 S, T からの最大流で埋められるかで判定する。s-t 流では s と t の間に両向きの辺を足して判定し、そのあとその辺を消して、残余グラフで s → t (最小なら t → s) に流せるだけ流す。最大流は中に持っている非再帰の Dinic で、1 回の呼び出しは O(V^2 E) (実際はもっと速い)。

`Graph<T>` には依存しない (辺が値を 2 つ持つため)。中の Dinic は private なので、`Graph/max-flow.hpp` や `Graph/gomory-hu.hpp` と一緒に貼っても名前はぶつからない。

## 使い方

- `FlowWithLowerBounds<Cap> f(n)`: 頂点数 n。Cap は `int` か `ll`。
- `f.add_edge(from, to, lo, hi)`: from → to に流量が [lo, hi] の辺を張り、辺番号 (0, 1, 2, ... と追加順) を返す。
- `f.max_flow(s, t)` / `f.min_flow(s, t)`: s-t 流の流量の最大 / 最小を `optional<Cap>` で返す。流れがなければ `nullopt`。
- `f.circulation()`: 循環流があれば true。
- `f.b_flow(b)`: 出る量 - 入る量 = b[v] (b の長さは n) の流れがあれば true。b の和が 0 でなければ false。
- `f.edges[i]`: i 番目の辺の `{from, to, lo, hi, flow}`。flow は直前に成功した (true / 値を返した) 呼び出しで見つけた流れ。

どの呼び出しも、毎回 `edges` から作り直して解くので、順番は自由で、間に `add_edge` してもよい。

```cpp
// 重み付き Dilworth: DAG (推移閉包) の各頂点を A[v] 回以上通るパスの本数の最小 = 重み最大の反鎖
FlowWithLowerBounds<ll> f(2 * n + 2);
int s = 2 * n, t = s + 1;
rep(v, n) {
    f.add_edge(s, v, 0, INF);
    f.add_edge(v, n + v, A[v], INF);
    f.add_edge(n + v, t, 0, INF);
}
for (auto [u, v] : less_pairs) f.add_edge(n + u, v, 0, INF);
ll ans = *f.min_flow(s, t);
```

## 注意

- 流れがないときは `max_flow` / `min_flow` が `nullopt`、`circulation` / `b_flow` が false を返し、`edges` の flow は変わらない (一度も成功していなければ lo)。
- lo = hi なら流量はその値に決まる。lo = 0 なら普通の容量 hi の辺。lo は負でもよい (逆向きに -lo まで流せる)。lo > hi の辺が 1 本でもあると、どの呼び出しも「流れがない」になる。
- 多重辺はそれぞれ別の辺として扱う。自己ループは流量保存に関係せず、flow は lo のまま。
- s = t なら、循環流があれば 0、なければ `nullopt`。
- s-t 流の流量は負にもなる (t → s の辺に下限があるときなど)。流量の取りうる値は [最小, 最大] の整数すべてなので、0 以上に限った最小は、最大が 0 以上なら `max(最小, 0)`、最大が負ならそういう流れはない。流量 F の流れそのものが欲しいときは b[s] = F, b[t] = -F (ほかは 0) で `b_flow` を呼ぶ (F が [最小, 最大] にあれば必ず成功する)。
- 上限を「無限」にしたいときは、ありうる流量より大きい値 (`INF` など) を使ってよい。ただし hi - lo、lo の絶対値の和、b の絶対値の和、実際の流量が Cap に収まること。
- 値は整数のみ (`double` には対応していない)。
- 手元で N = 1000, M = 10^4 のランダムなグラフ (容量 10^9 程度) で、`max_flow`, `min_flow`, `circulation`, `b_flow` がそれぞれ 2 ms 以下 (容量 5 以下の層状グラフ、ほとんどの辺が lo = 1 のグラフでも同程度)。ABC285 G の最大ケース (9 × 10^4 頂点、約 2.7 × 10^5 辺、容量 1) で、プロセス全体が 0.3 秒ほど。

## テスト

[`test/flow-with-lower-bounds/`](../../test/flow-with-lower-bounds/) にジェネレータ・解答・愚直解がある。愚直解は頂点 2〜5、辺 1〜6 の小さい入力で各辺の流量を [lo, hi] から全部試し、s-t 流の最大・最小、循環流、b-flow の有無を求める。解答側では、取り出した各辺の流量が上下限と流量保存を満たすか、失敗した呼び出しで flow が変わらないか、`b_flow` で流量 F の s-t 流が F ∈ [最小, 最大] のときだけ作れるかも確かめる。値を 10^12 倍したケース (`ll`) と、`int` で解いても同じ結果になるかも見る。自己ループ・多重辺・lo = hi・lo = 0・負の lo・lo > hi・s = t・n = 1・辺 0 本を含む。
