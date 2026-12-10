# 重心分解

コード: [`Graph/centroid-decomposition.hpp`](../../Graph/centroid-decomposition.hpp)

## 要確認: 解ける問題 (人がチェックする)

問題の選定は Claude の推測。このライブラリで解けることを確かめたら `[x]` にする。

- [ ] [ABC291 Ex - Balanced Tree](https://atcoder.jp/contests/abc291/tasks/abc291_h) (`par` をそのまま出力 (1-indexed で根は -1))
- [ ] [Library Checker - Frequency Table of Tree Distance](https://judge.yosupo.jp/problem/frequency_table_of_tree_distance) (重心ごとの距離の度数を畳み込む。FFT/NTT が別に要る)

## 説明

木の重心 (取り除くと残りの成分がどれも半分以下になる頂点) を取り除くことを繰り返し、重心木を作る。重心木の深さは O(log N) なので、「重心を通るパス」を重心ごとに数えると、木のパス全体を O(N log N) 回の処理で扱える。

## 使い方

- `CentroidDecomposition<T> cd(g)`: 木 (森でもよい) の `Graph<T>` から作る。O(N log N)
- `cd.par[v]`: 重心木での親 (根は -1)
- `cd.dep[v]`: 重心木での深さ (根は 0)。最大でも log2 N
- 重心 c が受け持つ部分木は「c から、`dep` が `dep[c]` より大きい頂点だけをたどって行ける範囲」。重心を通るパスを数えるときは、各重心 c からこの範囲を BFS / DFS する

```cpp
CentroidDecomposition<int> cd(g);
for (int c = 0; c < n; c++) {
    for (auto& e : g.g[c]) {
        if (cd.dep[e.to] <= cd.dep[c]) continue;
        // e.to から dep > dep[c] の頂点だけをたどる
    }
}
```

## 注意

- 再帰しない。N = 5 × 10^5 のパスで 0.12 秒、ランダムな木で 0.17 秒 (手元)。
- 重心が 2 つあるときにどちらを選ぶかは決まっていない。

## テスト

[`test/centroid-decomposition/`](../../test/centroid-decomposition/) にジェネレータ・解答・愚直解がある。距離ごとの頂点の組の個数を、重心分解 (解答) と全頂点からの BFS (愚直解) で比べる。解答側では、各重心で残りの成分が半分以下か、重心木の深さが log2 N 以下かも確かめる。パス・スター・森を含む。
