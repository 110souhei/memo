name: persistent-segment-tree
path: DataStructure/persistent-segment-tree.hpp
perf: N = Q = 2 × 10^5
problems: rectangle_sum, range_kth_smallest
ref: origin/main:segmenttree
---
- 内容: モノイド (値の型 S、結合 op、単位元 e をラムダなどの関数オブジェクトで渡す。既存の `segmenttree` (shown below as a reference) の形を参考に) の永続セグメント木。版は根の番号 (int) で表す。配列から最初の版を作る、点更新 (set / 加算などは op で) して新しい版の根を返す、版を指定した区間の集約 (半開区間)、点取得。ノードは vector のプールで持つ。
- 愚直解は版ごとに配列を丸ごとコピーして持つ。
