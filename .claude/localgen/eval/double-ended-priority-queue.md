name: double-ended-priority-queue
path: DataStructure/double-ended-priority-queue.hpp
perf: N = Q = 5 × 10^5
problems: double_ended_priority_queue
---
- 内容: 配列 1 本の interval heap。`push`、`min`、`max`、`pop_min`、`pop_max`、`size`、`empty`、配列からの O(N) 構築。比較関数を差し替えられるようにする。要素が 1 個のとき、同じ値が多いとき、空になってからの再利用を正しく扱う。`multiset` との使い分け (途中の要素を消せない代わりに速い) を docs に書く。
- 愚直解: 整列した `vector` か `multiset`。
