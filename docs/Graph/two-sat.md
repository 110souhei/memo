# 2-SAT

コード: [`Graph/two-sat.hpp`](../../Graph/two-sat.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ACL Practice H - Two SAT](https://atcoder.jp/contests/practice2/tasks/practice2_h)
- [ ] [Library Checker: 2-SAT](https://judge.yosupo.jp/problem/two_sat)

## 説明

真偽値の変数 x_0, ..., x_{n-1} について、「(x_i == f) または (x_j == h)」の形の節をすべて満たす割り当てがあるかを判定し、あれば 1 つ求める。含意グラフの強連結成分分解 (非再帰の Tarjan) で解く。

## 使い方

- `TwoSat ts(n)`: 変数 n 個。
- `ts.add_clause(i, f, j, h)`: 節「(x_i == f) または (x_j == h)」を足す。O(1)
  - 「x_i == f」を強制するときは `add_clause(i, f, i, f)`。
  - 「x_i と x_j の少なくとも一方は false」は `add_clause(i, false, j, false)`。
- `ts.satisfiable()`: 全部の節を満たせるか。O(n + m)
- `ts.answer()`: `satisfiable()` が true のあと、満たす割り当て (`vector<bool>`)。

## 注意

- グラフは中で持つので、グラフテンプレートには依存しない。

## テスト

[`test/two-sat/`](../../test/two-sat/) にジェネレータ・解答・愚直解がある。愚直解は 2^n 通りの割り当てを全部試す。返った割り当てがすべての節を満たすかは解答側で確かめる。
