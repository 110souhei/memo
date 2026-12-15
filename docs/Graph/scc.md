# 強連結成分分解 (SCC)

コード: [`Graph/scc.hpp`](../../Graph/scc.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice G - SCC](https://atcoder.jp/contests/practice2/tasks/practice2_g)
- [ ] [ACL Practice H - Two SAT](https://atcoder.jp/contests/practice2/tasks/practice2_h)
- [ ] [AOJ GRL_3_C - Strongly Connected Components](https://judge.u-aizu.ac.jp/onlinejudge/description.jsp?id=GRL_3_C)
- [ ] [ABC245 F - Endless Walk](https://atcoder.jp/contests/abc245/tasks/abc245_f)
- [ ] [ABC478 E - lt and le](https://atcoder.jp/contests/abc478/tasks/abc478_e)

## 説明

有向グラフ `Graph<T>` (`Graph/graph-template.hpp`) を強連結成分 (互いに行き来できる頂点の極大集合) に分解する。

- 成分番号は成分のトポロジカル順に `0, 1, ..., size()-1` と振る。つまり辺 u → v があれば `comp[u] <= comp[v]` (等号は u, v が同じ成分のとき)。
- 自己ループ・多重辺があってもよい。`add_edge` (無向) で張った辺は両向きの有向辺として扱う。
- 非再帰の Tarjan 法なので、N = 5*10^5 程度の深いグラフでもスタックで落ちない。

使いどころ:

- 縮約して DAG にする (DP、到達可能性)。縮約 DAG は `comp` と元の辺から作る: 辺 u → v で `comp[u] != comp[v]` なら `comp[u] → comp[v]`。
- 閉路の検出。
- 2-SAT: x と ¬x が同じ成分なら充足不能。そうでなければ `comp[x] > comp[¬x]` のとき x を真にする。

## 使い方

- `StronglyConnectedComponents<T> scc(g)`: g の頂点数 `n = g.g.size()` で分解する。O(N + M)。C++17 以降は `StronglyConnectedComponents scc(g);` で T を推論できる。
- `scc.comp[v]`: 頂点 v (0-indexed) が属する成分の番号。
- `scc.groups[k]`: 成分 k に属する頂点の一覧 (昇順)。
- `scc.size()`: 成分の個数。O(1)
- `scc[v]`: `comp[v]` と同じ。O(1)
- `scc.same(u, v)`: u と v が同じ成分か。O(1)

## テスト

[`test/scc/`](../../test/scc/) にジェネレータ・解答・チェッカーがある。トポロジカル順は一つに決まらないので、`naive.cpp` は出力を比べるのではなく、sol の答えが正しいかを判定するチェッカーになっている。
