name: prime-count
path: Math/prime-count.hpp
perf: N = 10^11
problems: counting_primes
---
- 内容: N 以下の素数の個数 π(N) を O(N^{3/4}) (Lucy DP) で求める関数。N は 10^11 程度まで。可能なら、全ての floor(N / i) での π の値を返す版 (構造体やペアの配列) と、N 以下の素数の和 (mod 998244353 や __int128 など、オーバーフローしない形で。どうするかは決めて docs に書く) も。
- 愚直解はエラトステネスの篩 (N は 10^6 程度まで)。gen は小さい N、平方数の前後、素数の前後を混ぜる。
