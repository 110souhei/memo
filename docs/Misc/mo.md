# Mo's algorithm

コード: [`Misc/mo.hpp`](../../Misc/mo.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC242 G - Range Pairing Query](https://atcoder.jp/contests/abc242/tasks/abc242_g)
- [ ] [ABC293 G - Triple Index](https://atcoder.jp/contests/abc293/tasks/abc293_g)
- [ ] [ABC174 F - Range Set Query](https://atcoder.jp/contests/abc174/tasks/abc174_f) (BIT のオフライン解法が想定。Mo だと時間が厳しいかもしれない)
- [ ] [ABC384 G - Abs Sum](https://atcoder.jp/contests/abc384/tasks/abc384_g) (BIT と組み合わせる)
- [ ] [Library Checker: Static Range Count Distinct](https://judge.yosupo.jp/problem/static_range_count_distinct)
- [ ] [Library Checker: Static Range Inversions Query](https://judge.yosupo.jp/problem/static_range_inversions_query) (BIT と組み合わせる)

## 説明

区間クエリをオフラインで並べ替えて、区間の端を 1 つずつ動かしながら答える。区間に要素を 1 つ足す・1 つ消す操作が速くできれば、N 要素・Q クエリで O(N √Q) 回の足し消しで全部に答えられる。

## 使い方

```cpp
Mo mo(n);
rep(i, q) mo.add(l[i], r[i]);   // [l, r)
int cur = 0;
vector<int> cnt(V), ans(q);
mo.run([&](int i) { if (cnt[a[i]]++ == 0) cur++; },   // 要素 i を入れる
       [&](int i) { if (--cnt[a[i]] == 0) cur--; },   // 要素 i を出す
       [&](int k) { ans[k] = cur; });                  // 今の区間は k 番目のクエリ
```

- `Mo mo(n)`: 列の長さ n。
- `mo.add(l, r)`: 半開区間 [l, r) のクエリを足す (0 <= l <= r <= n)。クエリ番号は追加順に 0, 1, 2, ...
- `mo.run(add, erase, out)`: 左右で同じ処理のとき。`add(i)` / `erase(i)` は要素 i を区間に入れる / 区間から出す、`out(k)` は今の区間がクエリ k の区間になったときに呼ばれる。
- `mo.run(add_left, add_right, erase_left, erase_right, out)`: 左端と右端で処理が違うとき (区間を列として持つときなど)。

## 注意

- 区間が空になる途中状態はあるが、l > r になることはない (先に広げてから縮める)。
- ブロックの大きさは n / √Q。偶数番目のブロックは r の昇順、奇数番目は降順に並べている。
- 足し消しが O(1) でないとき (BIT を使うなど) は、全体で O(N √Q log N) になる。

## テスト

[`test/mo/`](../../test/mo/) にジェネレータ・解答・愚直解がある。区間の種類数を 3 引数の `run` で、区間を左から読んだ列のハッシュを 5 引数の `run` (deque を持つ) で求め、各区間を直接見た結果と比べる。
