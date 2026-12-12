# 両端優先度付きキュー (interval heap)

コード: [`DataStructure/double-ended-priority-queue.hpp`](../../DataStructure/double-ended-priority-queue.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Double-Ended Priority Queue](https://judge.yosupo.jp/problem/double_ended_priority_queue) (配列から構築し、`push`, `pop_min`, `pop_max`。N = 0 がある)
- [ ] [ARC147 A - Max Mod Min](https://atcoder.jp/contests/arc147/tasks/arc147_a) (`pop_max` した値を `min` で割った余りを、0 でなければ `push` する)

## 説明

要素の追加と、最小・最大の両方の取り出しができる優先度付きキュー。`priority_queue` を 2 本持って削除済みの印を付ける方法の代わりになる。

配列 1 本を 2 個ずつの組に分け、組を区間 [最小, 最大] とみなして二分ヒープに並べる。親の区間が子の区間を含むので、根の組が全体の最小と最大になる。構築は O(N)、追加と取り出しは O(log N)。

`multiset` との使い分け:

- 追加と、最小・最大の参照・取り出しだけなら、こちらが速い (下の表)。
- 途中の要素の削除、値の検索、`lower_bound`、順番に見る操作はできない。必要なら `multiset` を使う。

## 使い方

- `DoubleEndedPriorityQueue<T> q`: 空で作る
- `DoubleEndedPriorityQueue q(v)`: `vector<T>` から作る。O(N)
- `DoubleEndedPriorityQueue<T, C> q(comp)`, `DoubleEndedPriorityQueue q(v, comp)`: 比較関数を指定する。`comp(a, b)` は a が b より小さいとき true (`sort` と同じ)。ラムダ式なら `C` は `decltype(comp)`
- `q.push(x)`: 追加する。O(log N)
- `q.min()`, `q.max()`: 最小・最大の要素。O(1)
- `q.pop_min()`, `q.pop_max()`: 最小・最大の要素を 1 つ取り除き、その値を返す。O(log N)
- `q.size()`, `q.empty()`: 要素数、空かどうか

## 注意

- `min`, `max`, `pop_min`, `pop_max` は空でないときだけ呼ぶ (確かめていない)。
- 「最小」は `comp` の順で先頭という意味。`greater<T>` を渡すと、`min()` が値の最大になる (`priority_queue` の `top()` とは向きが逆)。
- 比較で等しい要素のうち、どれが先に出るかは決まっていない。
- `min()`, `max()` は参照を返す。`push` や取り出しの後は使えない。
- 速度 (手元、`int`、初期の要素数 N = 5 × 10^5、操作 Q = 5 × 10^5、入出力を除く、構築 + 操作の秒数):

| 操作 | このライブラリ | `multiset` |
| --- | --- | --- |
| 追加と取り出しが半々 | 0.005 + 0.028 | 0.18 + 0.21 |
| 取り出しだけ | 0.004 + 0.032 | 0.15 + 0.04 |
| 半々で、値が 10 種類 | 0.004 + 0.015 | 0.06 + 0.05 |
| 追加だけ | 0.005 + 0.008 | 0.18 + 0.55 |

## テスト

[`test/double-ended-priority-queue/`](../../test/double-ended-priority-queue/) にジェネレータ・解答・愚直解がある。愚直解は、操作のたびに整列し直す `vector` の両端を見る。解答側では、組の区間の包含関係が保たれているか、入れた要素が過不足なく出てくるかも確かめる。`less`、`greater`、`string`、組を 1 つ目だけで比べるラムダ式の 4 通りで試す。N = 0 と 1、すべて同じ値、整列済み・逆順の初期値、空になってからの再利用を含む。
