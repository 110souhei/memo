name: range-parallel-union-find
path: DataStructure/range-parallel-union-find.hpp
perf: N = Q = 5 × 10^5
problems: unionfind_with_potential, range_parallel_unionfind
---
- 内容: `unite(a, b, k)` で i = 0..k-1 について a+i と b+i を併合する。2 のべき乗の長さごとに Union-Find を持ち、実際に併合が起きたときだけ下の段へ伝える方法で、全体 O(N log N α + Q α) 程度。`same`、`leader`、`size` も用意する。実際に併合が起きた頂点の組 (代表どうし) を受け取れるコールバックを付け、成分ごとの和などを呼び出し側で管理できるようにする。区間が重なる場合 (|a - b| < k)、a = b、k = 0 も正しく扱う。
- 既存の `union-find` や `rollback-union-find` と名前がぶつからない構造体名にし、このファイルだけで使えるようにする。
- 愚直解: 頂点の組を 1 つずつ普通に併合する。コールバックで管理した値 (成分ごとの和、その積の総和など) も比べる。
