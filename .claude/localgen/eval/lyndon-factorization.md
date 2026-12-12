name: lyndon-factorization
path: String/lyndon-factorization.hpp
perf: N = 10^6
problems: lyndon_factorization, debruijn_sequence
---
- 内容 (`string` と `vector<整数>` の両方で使えるようにする):
  - Duval の方法による Lyndon 分解 O(N)。区切りの位置の列を返す。
  - 辞書順最小の巡回シフトの開始位置 O(N) (同じ文字列になる位置が複数あるときは最小の番号)。
  - 各接頭辞の最小の接尾辞の開始位置 O(N) (正しく実装できる場合だけ。できなければ省いて報告する)。
  - 長さ n 以下の Lyndon 語を辞書順に列挙する関数と、それを使った de Bruijn 列 (k 種類の文字、長さ n)。
- 空文字列、長さ 1、全部同じ文字を正しく扱う。
- 愚直解: 定義どおりに調べる。分解は「各因子が Lyndon 語で、広義単調減少」を満たす区切りを全探索して一意に求める。de Bruijn 列はすべての長さ n の列が巡回的に 1 回ずつ現れることを sol の中で確かめる。
