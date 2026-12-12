# 64 分木による整数の集合 (Fast Set)

コード: [`DataStructure/fast-set.hpp`](../../DataStructure/fast-set.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Predecessor Problem](https://judge.yosupo.jp/problem/predecessor_problem) (01 文字列から構築し、`next` / `prev` の「なし」(n / -1) を -1 にして出す)
- [ ] [ABC228 D - Linear Probing](https://atcoder.jp/contests/abc228/tasks/abc228_d) (空いている位置の集合を `FastSet(string(N, '1'))` で持ち、`next(h % N)` が N なら `next(0)`)
- [ ] [ABC370 D - Cross Explosion](https://atcoder.jp/contests/abc370/tasks/abc370_d) (行ごと・列ごとに残っている壁の集合を持ち、`prev` / `next` で上下左右の最も近い壁を探して消す)
- [ ] [ABC330 E - Mex and Update](https://atcoder.jp/contests/abc330/tasks/abc330_e) (0 以上 N 以下の値ごとの個数を持ち、0 個の値の集合の `min` が mex)

## 説明

0 以上 n 未満の整数の集合を、64 分木のビット列 (各段の 1 ビットが下の段の 64 ビットに 1 があるかを表す) で持つ。挿入・削除・ある値以上の最小 / 以下の最大を O(log_64 N) で扱う。N = 10^7 でも 4 段で、メモリは約 N / 8 バイト。

値の範囲が小さく (配列で持てる程度)、`std::set` の `lower_bound` を速くしたいときに使う。「次の空き位置」「左右で最も近い残っている要素」など。

[`IntervalSet`](interval-set.md) (別ブランチ `lib/interval-set`) との使い分け:

- `FastSet`: 値が 0 以上 n 未満の int に収まり、要素を 1 つずつ足し引きする。`next` / `prev` / `min` / `max` が速い (定数倍が小さい)。
- `IntervalSet`: 値が long long の広い範囲にある、または区間 [l, r) をまとめて足し引きする。座標圧縮なしで使える。

## 使い方

- `FastSet st(n)`: 0 以上 n 未満の整数の空の集合。n >= 0。O(N / 64)
- `FastSet st(s)`: `s[i] == '1'` である i を入れた集合 (n = `s.size()`、'1' 以外の文字は入れない)。O(N)
- `st.insert(i)`: i を入れる。新しく入ったら true、すでにあれば false (`size` は変わらない)。0 <= i < n。O(log_64 N)
- `st.erase(i)`: i を消す。入っていて消えたら true、なければ false。範囲外の i は false。O(log_64 N)
- `st.contains(i)`: i が入っているか。範囲外の i は false。O(1)
- `st.next(i)`: i 以上の最小の要素。なければ n。i < 0 は 0 と同じ、i >= n は n を返す。O(log_64 N)
- `st.prev(i)`: i 以下の最大の要素。なければ -1。i >= n は n - 1 と同じ、i < 0 は -1 を返す。O(log_64 N)
- `st.min()`: 最小の要素。空なら n。`st.max()`: 最大の要素。空なら -1。O(log_64 N)
- `st.size()`: 要素数。`st.empty()`: 空か。O(1)
- `st.enumerate(l, r, f)`: [l, r) の要素 i について小さい順に `f(i)` を呼ぶ。l, r は範囲外でもよい (n 未満に切る。l >= r なら何もしない)。`f` の中で `st.erase(i)` してよい。O((K + 1) log_64 N) (K は列挙する個数)

## 注意

- 値と n は int。メモリは約 n / 8 バイト (n = 10^7 で約 1.3 MB)。
- `next` の「なし」は n、`prev` の「なし」は -1 (Predecessor Problem のように -1 を出す問題では `next` の結果が n かどうかを見る)。
- `insert` だけは範囲外の i を渡してはいけない (配列の外に書く)。
- 手元 (-O2) で N = 10^7、Q = 10^6 (挿入・削除・含むか・next・prev をランダムに、入出力は除く): 01 文字列からの構築が 9 ms、クエリが 7〜9 ms。同じ操作を `std::set` でやると、半分が 1 の初期状態で構築 225 ms・クエリ 1163 ms、空の初期状態でもクエリ 165 ms。

## テスト

[`test/fast-set/`](../../test/fast-set/) にジェネレータ・解答・愚直解がある。愚直解は `std::set` で、`lower_bound` / `upper_bound` から `next` / `prev` を出す。n = 0, 1, 2, 63, 64, 65, 127, 128, 129, 4095, 4096, 4097 と、段が 3 から 4 に増える境目の n = 262143, 262144, 262145 を含む。01 文字列からの構築 (空・ごく疎・半々・ほぼ全部・全部) と空からの構築、二重の挿入・削除、`next` / `prev` / `enumerate` への範囲外の値 (負、n 以上、INT_MIN、INT_MAX)、l > r の列挙、列挙しながらの削除を含む。
