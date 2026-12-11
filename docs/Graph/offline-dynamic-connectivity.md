# オフライン動的連結性

コード: [`Graph/offline-dynamic-connectivity.hpp`](../../Graph/offline-dynamic-connectivity.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Dynamic Graph Vertex Add Component Sum](https://judge.yosupo.jp/problem/dynamic_graph_vertex_add_component_sum) (`add_edge` / `erase_edge` / `add_value` / `query_sum` をそのまま使う)
- [ ] [ABC075 C - Bridge](https://atcoder.jp/contests/abc075/tasks/abc075_c) (全部の辺を足し、辺ごとに `erase_edge` → `query_count` → `add_edge`。成分の数が 2 以上なら橋)
- [ ] [ABC264 E - Blackout 2](https://atcoder.jp/contests/abc264/tasks/abc264_e) (発電所どうしを辺でつなぎ、都市の値を 1 にして、電線を消すたびに発電所の `query_sum`)
- [ ] [ABC229 E - Graph Destruction](https://atcoder.jp/contests/abc229/tasks/abc229_e) (頂点 i に接する辺を消してから `query_count` し、消した頂点の数を引く)

## 説明

辺の追加・削除と、連結性のクエリ (2 頂点が連結か、成分の大きさ、成分の数、成分の値の和) を先に全部受け取り、まとめて答える。

辺が 1 本以上ある時刻の区間を時間軸のセグメント木の O(log Q) 個の節点に載せ、根から非再帰で DFS する。節点に入るときにその辺を Undo 可能 Union-Find でつなぎ、出るときに取り消す。葉 (時刻) に着いたら、その時点のグラフでクエリに答える。全体で O(Q log Q log N)、メモリ O(N + Q log Q)。

頂点の値の加算は取り消さない操作として、Union-Find の木で頂点から根までの部分木の和に足す。葉は時刻順に訪れるので、加算はその後の時刻すべてに効く。

## 使い方

- `OfflineDynamicConnectivity dc(n)`: n 頂点、値はすべて 0。`OfflineDynamicConnectivity dc(a)` は頂点 i の値を `a[i]` (`vector<ll>`) にする
- `dc.add_edge(u, v)`: 辺 (u, v) を 1 本足す。多重辺もよい (自己ループは無視する)
- `dc.erase_edge(u, v)`: 辺 (u, v) を 1 本消す。その時点である辺に限る。u, v の順は問わない
- `dc.add_value(v, x)`: 頂点 v の値に x を足す
- `dc.query_same(u, v)`: u と v が連結か (1 / 0)
- `dc.query_size(v)`: v を含む連結成分の頂点数
- `dc.query_count()`: 連結成分の数
- `dc.query_sum(v)`: v を含む連結成分の値の和
- `dc.run()`: クエリの答えを、クエリを足した順に `vector<ll>` で返す。O(Q log Q log N)

`query_*` の戻り値は `run()` の結果での添字 (0, 1, 2, ...)。各クエリは、それより前に呼んだ辺の操作と値の加算がすべて済んだグラフに答える。

## 注意

- 同じ辺の本数を数え、1 本以上ある区間だけをセグメント木に載せるので、同じ辺を何度足したり消したりしてもよい。
- 値と和は `ll`。値の型を変えるなら `RollbackUnionFind` の `s` と `add` を直す (引き算ができる型が要る)。
- 再帰しないので、Q が大きくてもスタックは溢れない。`run()` は何度呼んでも同じ答えを返す。
- 手元で N = Q = 3 × 10^5 (辺の追加 3 割、削除 2 割、残りは値の加算と和のクエリ。前半に辺を足し続けて区間を長くしたものや、1000 頂点に辺を集めたものも) で 0.05〜0.08 秒。

## テスト

[`test/offline-dynamic-connectivity/`](../../test/offline-dynamic-connectivity/) にジェネレータ・解答・愚直解がある。愚直解はクエリのたびに、その時点の辺の多重集合と値から BFS で連結成分を作り直す。解答側では、値の加算をしない別のインスタンス (時刻の数が変わる) でも連結判定・成分の数・大きさが同じか、`run()` を 2 回呼んで同じかを確かめる。クエリのないケース、N = 1、多重辺・自己ループだらけ、パス、スター、同じ辺の追加・削除をクエリを挟まずに続けるケース (空の区間、消してすぐ足す) を含む。
