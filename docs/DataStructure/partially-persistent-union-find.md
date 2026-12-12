# 部分永続 Union-Find

コード: [`DataStructure/partially-persistent-union-find.hpp`](../../DataStructure/partially-persistent-union-find.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [AGC002 D - Stamp Rally](https://atcoder.jp/contests/agc002/tasks/agc002_d) (辺を番号順に `unite` し、質問ごとに時刻 t を二分探索。x と y が `same(t, x, y)` なら `size(t, x)`、そうでなければ両方のサイズの和が z 以上になる最小の t)
- [ ] [CODE THANKS FESTIVAL 2017 H - Union Sets](https://atcoder.jp/contests/code-thanks-festival-2017/tasks/code_thanks_festival_2017_h) (操作を順に `unite` し、質問は `connected_time(x, y)`)
- [ ] [ABC040 D - 道路の老朽化対策について](https://atcoder.jp/contests/abc040/tasks/abc040_d) (道路を年の新しい順に `unite` し、質問 (v, w) では年が w より新しい道路の本数を t として `size(t, v)`)

## 説明

`unite` のたびに時刻が 1 進み、過去の任意の時刻の連結性とサイズを問い合わせられる Union-Find。併合は最新の状態にだけできる (部分永続)。経路圧縮をせずサイズの大きいほうに併合し、各頂点に「根でなくなった時刻」を、各根にサイズの履歴を持つ。

使い分け:

- 版の木を先に全部読めるなら、Undo 可能 Union-Find (`DataStructure/rollback-union-find.hpp`、ブランチ `lib/rollback-union-find`) で版の木を DFS するのがいちばん軽い。
- 併合は最新の状態にだけ行い、過去の状態をオンラインで聞くならこれ。「何回目の併合で初めてつながったか」や、時刻での二分探索 (並列二分探索の代わり) に使う。
- 過去の版から分岐して併合したいなら、完全永続 Union-Find ([`persistent-union-find.md`](persistent-union-find.md))。

## 使い方

- `PartiallyPersistentUnionFind uf(n)`: 頂点 0, ..., n - 1。時刻 0 (初期状態)
- `uf.unite(a, b)`: 時刻を 1 進めて a と b を併合する。併合したら true。すでに同じ成分 (a = b を含む) でも時刻は進むので、時刻 t は「t 回目の `unite` の直後」になる。O(log N)
- `uf.now`: これまでの `unite` の回数 (= 今の時刻)
- `uf.leader(t, x)`: 時刻 t での x の成分の代表。O(log N)
- `uf.same(t, a, b)`: 時刻 t で a と b が同じ成分か。O(log N)
- `uf.size(t, x)`: 時刻 t での x の成分のサイズ。O(log N)
- `uf.connected_time(a, b)`: a と b が初めて同じ成分になった時刻 t (`same(t, a, b)` が真になる最小の t)。a = b なら 0、今もつながっていなければ -1。O(log N)

## 注意

- 時刻 t は 0 以上。t > `now` は `now` と同じ扱い。
- 経路圧縮をしないので `leader` は O(1) ではなく O(log N)。メモリは O(N + 併合の回数)。
- 手元で N = 2 × 10^5 を二項木状に併合 (根までの深さ 17) した後、ランダムな時刻の `same` / `size` / `connected_time` を 2 × 10^5 回ずつで 0.04 秒、20 MB。

## テスト

[`test/partially-persistent-union-find/`](../../test/partially-persistent-union-find/) にジェネレータ・解答・愚直解がある。愚直解は時刻ごとに成分番号の配列を丸ごと複製して持ち、`connected_time` は時刻を前から全部見る。`leader` は「代表が同じ頂点のうち最小のもの」に直して比べる。N = 1、N = 2、a = b ばかり、パス・スター状の併合、`now` を超える時刻を含む。
