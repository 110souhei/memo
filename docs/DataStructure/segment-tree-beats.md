# Segment Tree Beats

コード: [`DataStructure/segment-tree-beats.hpp`](../../DataStructure/segment-tree-beats.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Range Chmin Chmax Add Range Sum](https://judge.yosupo.jp/problem/range_chmin_chmax_add_range_sum) (そのまま `chmin` / `chmax` / `add` / `get_sum`)
- [ ] [ABC371 F - Takahashi in Narrow Road](https://atcoder.jp/contests/abc371/tasks/abc371_f) (b_i = X_i - i が広義単調増加になる。東へ動くなら `chmax(t, n, G - t)`、西へなら `chmin(0, t + 1, G - t)` で、移動回数は区間和の差)
- [ ] [ABC382 F - Falling Bars](https://atcoder.jp/contests/abc382/tasks/abc382_f) (R の大きいバーから順に、列ごとの「いちばん上のバーの行」(初期値 H + 1) の区間最小 - 1 が落ちた先。そこへ `chmin`)

## 説明

long long の列に対して、区間 chmin (a_i ← min(a_i, x))、区間 chmax、区間加算と、区間和・区間最大・区間最小を扱う。各ノードに最大値・狭義 2 番目の最大値・最大値の個数 (最小側も同じ) と和を持ち、chmin で変わるのが最大値だけのノードではそこで止める。ふつうの遅延セグメント木では chmin のあとの区間和が求まらないときに使う。

計算量は、更新 (chmin, chmax, add) がならし O(log^2 N)、取得が O(log N)、構築が O(N)。

## 使い方

- `SegmentTreeBeats seg(n)`: 長さ n、全部 0。O(N)
- `SegmentTreeBeats seg(a)`: `vector<ll> a` から作る。O(N)
- `seg.chmin(l, r, x)`: [l, r) の各 a_i を min(a_i, x) にする。ならし O(log^2 N)
- `seg.chmax(l, r, x)`: [l, r) の各 a_i を max(a_i, x) にする。ならし O(log^2 N)
- `seg.add(l, r, x)`: [l, r) の各 a_i に x を足す。ならし O(log^2 N)
- `seg.get_sum(l, r)`: [l, r) の和。空なら 0。O(log N)
- `seg.get_max(l, r)`, `seg.get_min(l, r)`: [l, r) の最大・最小。空ならそれぞれ -INF, INF。O(log N)
- `seg.get(k)`: a_k。O(log N)

添字は 0-indexed、区間は半開区間 [l, r)。l ≥ r なら更新は何もしない。

## 注意

- 値 (途中の値も含む) の絶対値を A として、2NA が long long に収まること (和と、chmin / chmax で和を直すときの積)。±10^12 程度ならオーバーフローしない (N = 2 × 10^5 なら A ≤ 10^13 程度まで大丈夫)。Library Checker の制約 (|a_i| ≤ 10^12) も満たす。
- 2 番目の値がないことを -INF, INF (prelude の `INF` = 2^62) で表すので、値が ±INF に近づいてはいけない。
- 取得も中で遅延を押し出すので const ではない。再帰の深さは O(log N)。
- 手元で N = Q = 2 × 10^5 (入出力を除く) が、ランダムな 6 種類の操作 (値は ±10^12) で 0.2 秒、Library Checker の `issue_1369_log2` と同じ作り方の入力で 0.06〜0.12 秒。

## テスト

[`test/segment-tree-beats/`](../../test/segment-tree-beats/) にジェネレータ・解答・愚直解がある。愚直解は配列をそのまま更新し、区間を見て和・最大・最小を出す。n = 0、n = 1、全部 0 の列 (`SegmentTreeBeats(n)` で作る)、値の幅が ±3 で同じ値ばかりの列、±10^12 の大きな値、空区間・全体の区間を含む。
