# 双対セグメント木

コード: [`DataStructure/dual-segment-tree.hpp`](../../DataStructure/dual-segment-tree.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker: Range Affine Point Get](https://judge.yosupo.jp/problem/range_affine_point_get)

## 説明

区間に作用素をかける操作と、1 点にかかっている作用素の取得を O(log N) で行う。区間の値の集約 (和や min) は要らず、「区間に足す・区間を代入して 1 点を見る」だけのときに、遅延セグメント木より簡単に使える。

作用素の合成が可換でなくても (代入やアフィン変換など)、かけた順に合成する。

## 使い方

- `DualSegmentTree seg(n, comp, id)`: 長さ n。`comp(f, g)` は「f をかけたあとに g をかける」作用素、`id` は何もしない作用素。
- `seg.apply(l, r, f)`: [l, r) に f をかける。O(log N)
- `seg.get(k)`: 位置 k にかかっている作用素 (かけた順に合成したもの)。初期値 a[k] に自分で作用させて使う。O(log N)

```cpp
// 区間加算・一点取得
DualSegmentTree seg(n, [](ll f, ll g) { return f + g; }, 0LL);
seg.apply(l, r, x);
ll v = a[k] + seg.get(k);

// 区間アフィン変換 (x -> b x + c)
using F = pair<ll, ll>;
auto comp = [](F f, F g) { return F{g.first * f.first % mod, (g.first * f.second + g.second) % mod}; };
DualSegmentTree seg2(n, comp, F{1, 0});
```

## 注意

- `get` は中で作用素を下に押し出すので const ではない。

## テスト

[`test/dual-segment-tree/`](../../test/dual-segment-tree/) にジェネレータ・解答・愚直解がある。順番が大事なアフィン変換で、配列に直接かける愚直解と比べる。
