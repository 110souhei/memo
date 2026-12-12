# 整数の K 乗根 (切り捨て)

コード: [`Math/kth-root.hpp`](../../Math/kth-root.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Kth Root (Integer)](https://judge.yosupo.jp/problem/kth_root_integer) (そのまま)
- [ ] [ABC361 F - x = a^b](https://atcoder.jp/contests/abc361/tasks/abc361_f) (b = 2, ..., 60 の `kth_root_floor(N, b) - 1` をメビウス関数で包除する)
- [ ] [ABC400 C - 2^a b^2](https://atcoder.jp/contests/abc400/tasks/abc400_c) (a ごとに `kth_root_floor(N >> a, 2)` 以下の奇数を数える)

## 説明

0 <= a < 2^64 と k >= 1 について、x^k <= a となる最大の x (floor(a^(1/k))) を誤差なしで求める。`powl` の近似値から始め、x^k を整数で (あふれを検出しながら) 計算して ±1 ずつ直す。O(k) 回の乗算を数回。

## 使い方

- `kth_root_floor(a, k)`: floor(a^(1/k))。a, k は `unsigned long long`、k >= 1。戻り値も `unsigned long long`

## 注意

- a = 0, 1 はそのまま a、k = 1 は a、k >= 64 は (a >= 2 なら) 1 を返す。a = 2^64 - 1 もよい。
- `long long` の値を渡すときは 0 以上であること (負の数は大きな符号なし整数になる)。
- 手元で T = 5 × 10^5 (a はランダム、k は 1 から 64) が 0.06 秒。

## テスト

[`test/kth-root/`](../../test/kth-root/) にジェネレータ・解答・愚直解がある。愚直解は [0, a] を二分探索し、x^k を `__int128` で a を超えた時点で打ち切って比べる。a = 0, 1, 2^64 - 1, 2^63, (2^32 - 1)^2 などの端、x^k とその ±1 (x^k が 2^64 にいちばん近い x を含む)、k >= 64 と 2^64 - 1 までの大きな k、小さい a を含む。
