# 最近点対

コード: [`Geometry/closest-pair.hpp`](../../Geometry/closest-pair.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Closest Pair of Points](https://judge.yosupo.jp/problem/closest_pair) (返した番号の 2 点を出力)

## 説明

点を x 座標で半分に分けて左右それぞれの最近点対を求め、中央の線から距離 d 未満の点だけを y 座標の順に見て、左右をまたぐ組を調べる (分割統治)。y 座標の順はマージソートと同時に作るので、全体で O(N log N)。

## 使い方

- `closest_pair(p)`: `p` は `vector<pair<long long, long long>>` (点は 2 個以上)。`{距離の 2 乗, i, j}` を返す。i, j は p での番号 (i ≠ j)

## 注意

- 整数座標で、距離の 2 乗が `long long` に収まること (座標の絶対値が 10^9 程度まで)。
- 同じ座標の点があれば距離 0 を返す。
- 再帰の深さは log N。
- 手元で N = 5 × 10^5 のランダムな点で 0.1 秒。

## テスト

[`test/closest-pair/`](../../test/closest-pair/) にジェネレータ・解答・愚直解がある。愚直解は全ての組を調べる。解答側では、返した 2 点の距離が返した値と一致するかも確かめる。重なる点、縦や斜めの一直線上の点を含む。
