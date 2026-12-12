# 永続 Union-Find

コード: [`DataStructure/persistent-union-find.hpp`](../../DataStructure/persistent-union-find.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Persistent UnionFind](https://judge.yosupo.jp/problem/persistent_unionfind) (G_{-1} を版 0 とし、i 番目のクエリが追加なら `ver[i] = uf.unite(ver[k], u, v)`、判定なら `uf.same(ver[k], u, v)`)

## 説明

過去のどの版からでも併合して新しい版を作れる (完全永続) Union-Find。親とサイズの配列を永続配列 (8 分木の経路コピー) で持ち、経路圧縮をせずサイズの大きいほうに併合する。1 回の併合で書き換えるのは 2 か所なので、新しく作るノードは 2 log_8 N 個まで。2 回目の書き換えでは、同じ併合で作ったノードをそのまま書き換えて共有する。

使い分け:

- 版の木を先に全部読めるなら、Undo 可能 Union-Find (`DataStructure/rollback-union-find.hpp`、ブランチ `lib/rollback-union-find`) で版の木を DFS するほうが速く、メモリも O(N + Q) で済む。
- 併合が最新の状態にだけで、過去の状態を聞くだけなら、部分永続 Union-Find ([`partially-persistent-union-find.md`](partially-persistent-union-find.md)) のほうが速くて軽い。
- オンラインで (先読みできずに) 過去の版から分岐するときにこれを使う。

## 使い方

- `PersistentUnionFind uf(n)`: 頂点 0, ..., n - 1。版 0 が初期状態
- `uf.unite(ver, a, b)`: 版 ver に辺 (a, b) を足した新しい版の番号を返す。版の番号は呼んだ順に 1, 2, ... (版 ver は変わらない)。すでに同じ成分 (a = b を含む) でも新しい番号を返し、中身は ver と同じ (ノードは増えない)。O(log N log_8 N)
- `uf.leader(ver, x)`: 版 ver での x の成分の代表。O(log N log_8 N)
- `uf.same(ver, a, b)`: 版 ver で a と b が同じ成分か。O(log N log_8 N)
- `uf.size(ver, x)`: 版 ver での x の成分のサイズ。O(log N log_8 N)

## 注意

- 版の数は `uf.root.size()`。存在しない版を渡さないこと。
- 分岐数は `LG` (B = 2^LG) で変えられる。B = 16 も試したが、手元では少し遅く、メモリはほぼ同じだった。
- メモリは初期状態が O(log N) (全部同じ値なのでノードを共有する)、併合 1 回で int 8 個のノードを最大 2 log_8 N 個。
- 手元で N = Q = 2 × 10^5 のとき、Library Checker 風 (半分が併合、版はランダム) で 0.04 秒・70 MB、全部が併合 (版はランダム) で 0.08 秒・136 MB (vector の伸長を含むピーク)、二項木状に併合 (根までの深さ 17) した後に `same` で 0.03 秒。

## テスト

[`test/persistent-union-find/`](../../test/persistent-union-find/) にジェネレータ・解答・愚直解がある。愚直解は版ごとに成分番号の配列を丸ごと複製して持つ。`leader` は「代表が同じ頂点のうち最小のもの」に直して比べ、`unite` の返す版の番号と併合後のサイズは解答側で確かめる。N = 1、N = 2、永続配列の段の境目 (N = 8, 9, 64, 65, 513 など)、a = b ばかり、パス・スター状の併合、最新・最近・ランダム・初期の版からの分岐を含む。
