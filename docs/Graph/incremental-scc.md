# 辺を足していく強連結成分 (Incremental SCC、オフライン)

コード: [`Graph/incremental-scc.hpp`](../../Graph/incremental-scc.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [Library Checker - Strongly Connected Components (Incremental)](https://judge.yosupo.jp/problem/incremental_scc) (返った時刻の順に Union-Find で併合し、併合するたびに 2 成分の重みの和の積を足す。下の例そのもの)

## 説明

N 頂点 0 辺の有向グラフに辺 e_0, e_1, ..., e_{M-1} を順に足していく。辺 0..t を足し終えた時点を時刻 t として、各辺 i について「2 端点が同じ強連結成分に入る最初の時刻」t_i (i ≤ t_i ≤ M - 1) を求める。入らなければ M。

時刻 t の強連結成分は、t_i ≤ t の辺だけを無向辺と見たときの連結成分と一致する (閉路に乗る辺の端点は同じ成分にあり、閉路に乗らない辺を取り除いても強連結成分は変わらない)。なので辺を t_i の小さい順に Union-Find で併合していけば、各時刻の強連結成分が得られる。成分ごとの値の和・個数・成分の数などを時刻ごとに求められる。

求め方は時刻の分割統治。「答えが [l, r) にある辺」の集合に対して、中央 mid について番号 mid 未満の辺だけで (答えが l 未満の辺で縮約済みのグラフの) 強連結成分を求め、両端が同じ成分になった辺を [l, mid) 側、残りを [mid, r) 側に振り分ける。各辺は O(log M) 個の部分問題に現れ、強連結成分は非再帰の Tarjan 法で求めるので、全体で O(N + M log M) (Union-Find の α は省略)。辺の列を先に全部知っている必要がある (オフライン)。

## 使い方

- `incremental_scc(n, es)`: `es` は有向辺 `{from, to}` の列 (0-indexed、足す順)。長さ M = `es.size()` の `vector<int>` を返し、i 番目は辺 i の 2 端点が同じ強連結成分に入る最初の時刻、入らなければ M。O(N + M log M)
- `incremental_scc(g)`: `Graph<T>` 版。`add_d_edge` で足した順 (辺の番号 `idx` の順) に足したものとして同じ値を返す。`add_edge` (無向) で作ったグラフには使えない

例: 各時刻 t の X = Σ_{i<j, 同じ成分} x_i x_j mod 998244353 (Library Checker の形式)。2 成分を併合すると X は 2 成分の重みの和の積だけ増える。

```cpp
vector<int> t = incremental_scc(n, es);
vector<vector<int>> at(m + 1);   // at[m] は最後まで同じ成分に入らない辺 (併合しない)
for (int i = 0; i < m; i++) at[t[i]].push_back(i);
vector<int> par(n);
iota(par.begin(), par.end(), 0);
auto root = [&](int v) {
    while (par[v] != v) v = par[v] = par[par[v]];
    return v;
};
vector<ll> sum = x;   // 根に成分の重みの和を持つ
ll X = 0;
for (int i = 0; i < m; i++) {
    for (int e : at[i]) {
        int a = root(es[e].first), b = root(es[e].second);
        if (a == b) continue;
        X = (X + sum[a] * sum[b]) % mod;
        par[b] = a;
        sum[a] = (sum[a] + sum[b]) % mod;
    }
    printf("%lld\n", X);   // 時刻 i の答え
}
```

## 注意

- `Graph` 版があるので、辺の列版だけ使うときも `Graph/graph-template.hpp` を先に貼る。
- 自己ループの答えは足した時刻そのもの。すでに同じ成分にある 2 頂点を結ぶ辺も同じ。多重辺はそれぞれ別の辺として答えを持つ。
- 入らないときの値は -1 ではなく M。時刻で振り分ける配列は長さ M + 1 にするか、M を飛ばす。
- 再帰は時刻の分割統治 (深さ O(log M)) だけで、強連結成分は非再帰なので、長いパスや大きな閉路でもスタックは溢れない。
- 手元 (-O2、`incremental_scc` の呼び出しのみ) で、N = M = 5 × 10^5 のランダムなグラフで 0.50 秒、N = 5 × 10^5 の閉路の辺をばらばらの順に足すケースで 0.50 秒、N = 2 × 10^5, M = 5 × 10^5 のランダムなグラフで 0.33 秒。Library Checker の制約は N, M ≤ 5 × 10^5。
- 辺の削除や、次に足す辺が前の答えで決まるオンラインの問題には使えない。

## テスト

[`test/incremental-scc/`](../../test/incremental-scc/) にジェネレータ・解答・愚直解がある。入力は Library Checker と同じ形式で、辺ごとの時刻と各時刻の X を出して比べる。愚直解は辺を 1 本足すごとに到達可能性 (bit 集合) を更新し、互いに到達できるかどうかで時刻と X を数え直す。解答側では `Graph` 版と辺の列版の結果が一致するかも確かめる。N = 1、M = 0、自己ループ、同じ辺ばかりの多重辺、閉路の辺をばらばらの順に足すもの、パスに逆向きの辺を足すもの、スター、DAG に偏ったグラフを含む。
