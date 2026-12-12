# Stern-Brocot 木と有理数の近似

コード: [`Math/stern-brocot.hpp`](../../Math/stern-brocot.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Stern–Brocot Tree](https://judge.yosupo.jp/problem/stern_brocot_tree) (`encode`, `decode`, `lca`, `ancestor`, `range`)
- [ ] [Library Checker - Rational Approximation](https://judge.yosupo.jp/problem/rational_approximation) (`approximate`)
- [ ] [ABC333 G - Nearest Fraction](https://atcoder.jp/contests/abc333/tasks/abc333_g) (r を x / 10^18 として `approximate`。2 つの候補の近い方を `__int128` で比べて選ぶ)
- [ ] [ABC294 F - Sugar Water 2](https://atcoder.jp/contests/abc294/tasks/abc294_f) (「濃度が p/q 以上の組が K 個以上」を判定にして `search(400000, ok)`。下側の分数が答え)

## 説明

Stern-Brocot 木は、正の有理数 (既約分数) を 1 つずつ頂点に持つ二分探索木。根は 1/1 で、左の部分木には小さい数、右の部分木には大きい数がある。根からの道を「同じ向きに何回進むか」の列で持つと、長さは連分数展開と同じ O(log(max(p, q))) になる。

- 分数と道の変換、LCA、祖先、部分木の表す区間
- 分子・分母が n 以下の分数の上の二分探索。実数の二分探索と違って、境界の分数がちょうど求まる
- 分子・分母が n 以下で x/y に最も近い、下側と上側の分数

## 使い方

関数はどれも `static` で、`SternBrocot::lca({1, 2}, {2, 3})` のように呼ぶ。分数は `Frac = pair<ll, ll>` の (分子, 分母)。番兵として 0/1 は (0, 1)、無限大は (1, 0) で表す。

- `encode(f)`: 根から f までの道。`vector<pair<char, ll>>` で、要素は (`'L'` か `'R'`, 回数)。根は空。O(log)
- `decode(path)`: 道の先の分数。O(道の要素数)
- `lca(a, b)`: 最も深い共通の祖先。a と b の間 (両端を含む) で最も分母・分子が小さい分数でもある。O(log)
- `ancestor(f, d)`: 深さ d の祖先 (根が深さ 0、f 自身も含む)。なければ (-1, -1)。O(log)
- `range(f)`: f の部分木にある分数全体が作る開区間の {下限, 上限}。`interval(path)` は道から直接求める。O(log)
- `search(n, ok)`: `ok(p, q)` は、p/q が小さいとき true、大きいとき false になる単調な判定。分子・分母が n 以下の分数のうち {true の最大, false の最小} を返す。なければ (0, 1)、(1, 0)。判定は O(log n) 回
- `approximate(n, x, y)`: 分子・分母が n 以下の分数のうち {x/y 以下の最大, x/y 以上の最小}。x >= 0, y >= 1 で、約分していなくてよい。x/y 自身が条件を満たせば両方とも x/y。なければ (0, 1)、(1, 0)。O(log)

## 注意

- 値と n は 10^18 まで。`encode`, `lca`, `ancestor`, `range` の引数は分子・分母とも 1 以上 (約分していなくても動く)。`decode` は結果が `long long` に収まること。
- `search` の判定に渡るのは 1 <= p, q <= n の既約分数だけ。0/1 は true、1/0 は false とみなし、判定は呼ばない。判定の中の積は呼ぶ側で `__int128` などを使う。
- `search` の判定の回数は、手元で n = 10^18 のとき多くて 142 回、ランダムな境界で平均 104 回。向きが変わった直後の 1 回は結果が分かっているので省いている。
- 手元で、値が 10^18 付近の 10^5 クエリが、`encode` と `decode` の往復で 0.03〜0.06 秒、`lca` が 0.06〜0.14 秒、`ancestor` が 0.07 秒、`approximate` が 0.04〜0.09 秒、`search` (`__int128` の比較) が 0.04〜0.06 秒。遅い方は、道が最も長くなるフィボナッチ数の比が多い。

## テスト

[`test/stern-brocot/`](../../test/stern-brocot/) にジェネレータ・解答・愚直解がある。愚直解は木を 1 段ずつ降りて道・LCA・祖先・区間を求め、近似と二分探索は n <= 50 の分数を全部調べる。根、整数、1/n、x = 0、n = 1、いつも true / false の判定、境界が無理数になる判定、番兵が答えになる場合を含む。10^18 までの大きい値 (フィボナッチ数の比、近い 2 数を含む) は、隣り合う分数の行列式が 1 であることなどの性質と、`search` の判定の回数を `sol.cpp` の中で確かめる。
