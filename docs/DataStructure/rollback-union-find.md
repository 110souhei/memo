# Undo 可能 Union-Find

コード: [`DataStructure/rollback-union-find.hpp`](../../DataStructure/rollback-union-find.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Persistent UnionFind](https://judge.yosupo.jp/problem/persistent_unionfind) (版の木を DFS し、子に入るとき `unite`、出るとき `undo`)
- [ ] [ABC302 Ex - Ball Collector](https://atcoder.jp/contests/abc302/tasks/abc302_h) (木を DFS しながら `unite` / `undo`。成分ごとの辺の数も別に持つ)

## 説明

経路圧縮をせず、サイズの大きいほうに併合するだけの Union-Find。併合で書き換えるのは 2 か所だけなので、それを履歴に積めば直前の併合を O(1) で取り消せる。

## 使い方

- `RollbackUnionFind uf(n)`
- `uf.unite(a, b)`: 併合したら true。同じ成分のときも 1 回の操作として履歴に積む (`undo` の回数を数えやすいように)。O(log N)
- `uf.find(x)`, `uf.same(a, b)`, `uf.size(x)`: O(log N)
- `uf.count()`: 連結成分の数
- `uf.undo()`: 直前の `unite` を取り消す。O(1)
- `uf.snapshot()`: これまでの `unite` の回数 (= 時点)。`uf.rollback(t)` でその時点まで戻す

## 注意

- 経路圧縮をしないので、`find` は O(1) ではなく O(log N)。
- 取り消すものがないのに `undo` を呼ばないこと。

## テスト

[`test/rollback-union-find/`](../../test/rollback-union-find/) にジェネレータ・解答・愚直解がある。愚直解は成分番号の配列を併合ごとに丸ごと履歴に積む。同じ成分どうしの `unite` の取り消しと、入れ子の `snapshot` / `rollback` を含む。
