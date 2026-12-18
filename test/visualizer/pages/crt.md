title: 中国剰余定理 (CRT)
lead: 「x を m_i で割った余りが r_i」をいくつも満たす x を、2 つずつ拡張ユークリッドの互除法でまとめて求める。
source: Math/crt.hpp
complexity: 式 1 つにつき O(log m)

## 定義
x ≡ r_1 (mod m_1), x ≡ r_2 (mod m_2), ... をすべて満たす x を求める。解があれば、それは x ≡ r (mod lcm(m_1, m_2, ...)) という 1 つの式にまとまる。これを中国剰余定理という。

いまの解 x ≡ r (mod m) と次の式 x ≡ r_i (mod m_i) をまとめる。x = r + m t とおくと、m t ≡ r_i - r (mod m_i) を解けばよい。g = gcd(m, m_i) とすると、r_i - r が g で割り切れなければ解はない。割り切れれば、t ≡ (r_i - r)/g × (m/g の逆数) (mod m_i/g) で、逆数は拡張ユークリッドの互除法で求まる。新しい解は x ≡ r + m t (mod lcm(m, m_i))。

## 疑似コード
init|x ≡ 0 (mod 1) から始める
gcd|各式 x ≡ r_i (mod m_i): g ← gcd(m, m_i) (拡張ユークリッドの互除法で m/g の逆数も求める)
none|    r_i - r が g で割り切れなければ: 解なし
merge|    t ← (r_i - r)/g × (m/g の逆数) mod (m_i/g), r ← r + m t, m ← lcm(m, m_i)
end|x ≡ r (mod m) が全部の式の解

## 用語
x ≡ r (mod m): x を m で割った余りが r であること。
lcm: 最小公倍数。

## 凡例
cell done: いままでの式を全部満たす数
cell cur: いまの式
cell active: まとめ終えた式

## 問題
- [ABC193 E - Oversleeping](https://atcoder.jp/contests/abc193/tasks/abc193_e) 時刻の範囲ごとに CRT
- [ABC186 E - Throne](https://atcoder.jp/contests/abc186/tasks/abc186_e) 拡張ユークリッドの互除法で一次合同式を解く
- [yukicoder - No.187 中華風 (Hard)](https://yukicoder.me/problems/no/187) 法が互いに素でない場合

## 実装
Input: Viz.parsePoints(text, { min: 1, max: 4, lo: 0, hi: 12 }) gives pairs [r, m]; check 1 <= m <= 12 and 0 <= r < m else Viz.fail('各行は「r m」(1 ≦ m ≦ 12、0 ≦ r < m) にしてください'). parse returns the array of [r, m]. inputHelp: 式 x ≡ r (mod m) を「r m」の形で 1 行ずつ (4 個まで、1 ≦ m ≦ 12)。
Presets: 基本の例 (2 3 / 3 5 / 2 7); 互いに素でない (1 4 / 3 6); 解がない (1 4 / 2 6); 同じ法 (5 8 / 5 8 / 1 2).
Random: 3 lines with m random in 2..9 and r random in 0..m - 1.
ext_gcd(a, b) returns [g, x] with a x ≡ g (mod b) (iterative).
Views: table '式' (head 0..k-1 (one column per equation), rows r and m; the current equation 'cur', the merged ones 'active'); table 'x = 0〜47 のうち、いままでの式を全部満たすもの' (head 0..23, rows '0〜23' and '24〜47' with the numbers themselves; the numbers that satisfy all merged equations 'done'); list 'いまの解' (one item `x ≡ ${r} (mod ${m})` or `解なし`).
Steps: first at [init] `x ≡ 0 (mod 1) から始める。どの数も満たす。`; per equation at [gcd, merge] `x ≡ ${ri} (mod ${mi}) をまとめる。gcd(${m}, ${mi}) = ${g}、t = ${t} なので、x ≡ ${r} (mod ${m'})。` or at [gcd, none] `x ≡ ${ri} (mod ${mi}) をまとめる。gcd(${m}, ${mi}) = ${g} で、${ri} - ${r} = ${d} は ${g} で割り切れないので、解はない。` (then stop); last at [end] `答えは x ≡ ${r} (mod ${m})。いちばん小さい 0 以上の解は ${r}。` (not after 'none').
Result: null if there is no solution, else [r, m] with 0 <= r < m.

## 愚直解
input: array of [r, m]. L = lcm of all m. Try x = 0, 1, ..., L - 1 and return [x, L] for the first x with x % m == r for every pair; null if none.
