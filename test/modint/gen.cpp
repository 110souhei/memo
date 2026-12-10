// modint のテスト入力を作る。使い方: gen <seed> > in.txt
// 形式:
//   MOD
//   OPS            (変数 v[0..3] に対する演算列。各行は 演算番号 と引数。sol.cpp / naive.cpp 参照)
//   N Q
//   a_0 ... a_{N-1}
//   Q 行のクエリ  (遅延セグ木に乗せたときの区間アフィン変換・区間和など)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;

mt19937_64 rng;
ll rnd(ll lo, ll hi) { return lo + (ll)(rng() % (ull)(hi - lo + 1)); }

const vector<ll> mods = {1,       2,          3,          4,          6,         7,
                         1000000, 998244353,  1000000007, 2147483646, 2147483647};
ll M;

// long long の値: 小さい値・境界値・64bit 全域を混ぜる
ll val_ll() {
  int t = rnd(0, 5);
  if (t == 0) return rnd(-20, 20);
  if (t == 1) {
    vector<ll> e = {LLONG_MIN, LLONG_MAX, 0, 1, -1, M, -M, M - 1, -(M - 1), M + 1, -(M + 1),
                    INT_MIN, INT_MAX, 2 * M, -2 * M};
    return e[rnd(0, (ll)e.size() - 1)];
  }
  if (t == 2) return rnd(-M, M);
  return (ll)rng();
}

ull val_ull() {
  int t = rnd(0, 3);
  if (t == 0) return rnd(0, 20);
  if (t == 1) {
    vector<ull> e = {ULLONG_MAX, (ull)LLONG_MAX + 1, 0, (ull)M, (ull)M * 3, (ull)M - 1};
    return e[rnd(0, (ll)e.size() - 1)];
  }
  return rng();
}

// pow の指数: 負も含む
ll val_exp() {
  int t = rnd(0, 4);
  if (t == 0) return rnd(-5, 20);
  if (t == 1) {
    vector<ll> e = {LLONG_MIN, LLONG_MAX, 0, -1, M - 1, M - 2, -(M - 2)};
    return e[rnd(0, (ll)e.size() - 1)];
  }
  return (ll)rng();
}

int main(int argc, char **argv) {
  ll seed = argc > 1 ? atoll(argv[1]) : 0;
  rng.seed(seed);

  // 小さい法 (0 や割り切れない値がよく出る) と大きい法を半々くらいで
  if (rnd(0, 1)) {
    M = mods[rnd(0, 6)];
  } else {
    M = mods[rnd(6, (ll)mods.size() - 1)];
  }
  cout << M << "\n";

  const int K = 4;
  int ops = rnd(1, 300);
  cout << ops << "\n";
  for (int q = 0; q < ops; q++) {
    int op = rnd(0, 21);
    int i = rnd(0, K - 1), j = rnd(0, K - 1), k = rnd(0, K - 1);
    cout << op;
    switch (op) {
      case 0: cout << " " << i << " " << val_ll(); break;
      case 1: cout << " " << i << " " << val_ull(); break;
      case 2: cout << " " << i << " " << val_ll() << " " << val_ll(); break;
      case 3: cout << " " << i << " " << val_ll(); break;
      case 4: case 5: case 6: case 7: cout << " " << i << " " << j << " " << k; break;
      case 8: case 9: case 10: case 11: case 12: case 13: case 15:
        cout << " " << i << " " << j;
        break;
      case 14: cout << " " << i << " " << j << " " << val_exp(); break;
      case 16: case 17: case 18: case 19: case 20:
        cout << " " << i << " " << j << " " << val_ll();
        break;
      case 21: cout << " " << i << " " << rnd(INT_MIN, INT_MAX); break;
    }
    cout << "\n";
  }

  int n = rnd(0, 3) == 0 ? rnd(1, 300) : rnd(1, 20);
  int Q = rnd(1, 300);
  cout << n << " " << Q << "\n";
  for (int i = 0; i < n; i++) cout << val_ll() << (i + 1 < n ? " " : "\n");
  for (int q = 0; q < Q; q++) {
    int t = rnd(0, 9);
    ll l = rnd(0, n), r = rnd(0, n);
    if (l > r) swap(l, r);
    ll p = rnd(0, n - 1);
    cout << t;
    switch (t) {
      case 0: cout << " " << l << " " << r << " " << val_ll() << " " << val_ll(); break;
      case 1: case 6: cout << " " << l << " " << r; break;
      case 2: case 7: cout << " " << p << " " << val_ll(); break;
      case 3: case 9: cout << " " << p; break;
      case 4: cout << " " << p << " " << val_ll() << " " << val_ll(); break;
      case 5: cout << " " << l << " " << r << " " << val_ll(); break;
      case 8: break;
    }
    cout << "\n";
  }
}
