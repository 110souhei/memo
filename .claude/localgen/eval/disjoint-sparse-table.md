name: disjoint-sparse-table
path: DataStructure/disjoint-sparse-table.hpp
perf: N = Q = 5 × 10^5
problems: static_range_sum, staticrmq
ref: lib/sparse-table:DataStructure/sparse-table.hpp
---
- 内容: 静的な列に対し、結合的な演算 (半群でよい。冪等でなくてよい、可換でなくてよい) の区間の集約を前計算 O(N log N)、クエリ O(1) で答える。`DisjointSparseTable(v, f)` と `query(l, r)` (半開区間、l < r)。別ブランチの `DataStructure/sparse-table.hpp` (shown below as a reference) の形 (コンストラクタ・メソッド名) に合わせるが、依存はしない。
- 愚直解は順に結合する。可換でない演算 (一次関数の合成 mod 998244353) と和、min でテストする。N = 1、l + 1 = r を含む。
