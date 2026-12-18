title: 線形篩 (最小の素因数)
lead: N 以下のすべての数の「いちばん小さい素因数」を、どの合成数にもちょうど 1 回だけ書き込んで求める。
source: Math/linear-sieve.hpp
complexity: O(N)

## 定義
2 以上 N 以下のすべての整数について、いちばん小さい素因数 lpf を求める。lpf があれば、どの数も lpf で割り続けるだけで素因数分解できる。

i を小さい順に見て、lpf[i] が空なら i は素数である。次に、lpf[i] 以下の素数 p について、i × p の最小の素因数を p と書く。合成数 x は、必ず「x / lpf[x] を i、lpf[x] を p」としたときにだけ書かれる。同じマスに 2 回書くことがないので、O(N) で終わる。エラトステネスの篩では、12 を 2 と 3 の両方で消すような重複がある。

## 疑似コード
init|lpf をすべて空, primes を空にする
loop|i = 2, 3, ..., N の順に:
prime|    lpf[i] が空なら: lpf[i] ← i, primes に i を加える
mul|    primes の各 p について (p ≦ lpf[i] かつ i × p ≦ N):
write|        lpf[i × p] ← p
end|全部の lpf が決まった

## 用語
lpf: least prime factor。その数を割り切る、いちばん小さい素数。
素因数分解: x を lpf[x] で割ることを 1 になるまでくり返すと、素因数が小さい順に出てくる。

## 凡例
cell cur: いまの i
cell active: いま書き込んだマス
cell range: lpf が決まった合成数
cell done: 素数

## 問題
- [ABC215 D - Coprime 2](https://atcoder.jp/contests/abc215/tasks/abc215_d) 全部の数を素因数分解する
- [ABC177 E - Coprime](https://atcoder.jp/contests/abc177/tasks/abc177_e) 全部の数を素因数分解する
- [Library Checker - Enumerate Primes](https://judge.yosupo.jp/problem/enumerate_primes) 素数だけを列挙する

## 実装
Input: one integer N, 2 <= N <= 60, else Viz.fail('2〜60 の整数を 1 つ書いてください'). parse returns the number. inputHelp: 整数 N を 1 つ書く (2〜60)。
Presets: 30 まで (30); 50 まで (50); 60 まで (60).
Random: a random integer 12..60.
Views: main table 'lpf (最小の素因数)' (head = 0..9, rows of 10: row r has the numbers 10r..10r+9, name = `${10 * r}`; cells of 0, 1 and numbers > N null; a number without lpf has { v: '' }; otherwise v = lpf: 'done' (group 0) if the number is prime, else 'range'; 'active' instead of 'range' if it was written in this step; plus 'cur' for i); list 'primes' (state done).
Steps: first at [init] `表は空。i = 2 から順に見る。`; per i one step after all its writes with at = [loop] plus [prime] if i is prime, plus [mul, write] if something was written: `i = ${i} は空なので素数。` or `i = ${i} の最小の素因数は ${lpf[i]}。` followed by `${i × p = x pairs as "${i}×${p} = ${x}" joined with '、'} に書き込む。` or, if nothing was written, `${i} × 2 = ${2 * i} は N を超えるので、書き込みはない。`; last at [end] `全部の lpf が決まった。素数は ${count} 個。`
Result: the array lpf[2..N].

## 愚直解
input: a number N. Result: the array of the smallest prime factor of 2, 3, ..., N (trial division from 2 up).
