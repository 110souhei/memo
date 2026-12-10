// sol.cpp の愚直解。modint を使わず long long / __int128 で直接 mod を取る。
// 逆元はオイラーの定理 a^{phi(M)-1} で求める (ライブラリの拡張ユークリッドとは別の方法)。
// 遅延セグ木の部分は配列をそのまま書き換える。
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
typedef unsigned long long ull;
typedef __int128 i128;

ll M, PHI;

// v mod M を [0, M) で返す (名前を norm にすると std::norm が呼ばれるので注意)
ll md(i128 v) { return (ll)(((v % M) + M) % M); }
ll mul(ll a, ll b) { return (ll)((i128)a * b % M); }
ll pw(ll a, ull e) {
  ll res = 1 % M;
  for (; e > 0; e >>= 1) {
    if (e & 1) res = mul(res, a);
    a = mul(a, a);
  }
  return res;
}
bool invertible(ll a) { return std::gcd(a, M) == 1; }
ll inv(ll a) { return pw(a, PHI - 1); }
ll phi(ll m) {
  ll res = m;
  for (ll p = 2; p * p <= m; p++) {
    if (m % p == 0) {
      while (m % p == 0) m /= p;
      res -= res / p;
    }
  }
  if (m > 1) res -= res / m;
  return res;
}

int main() {
  cin >> M;
  PHI = phi(M);
  cout << M << "\n";

  const int K = 4;
  vector<ll> V(K, 0);
  int ops;
  cin >> ops;
  for (int q = 0; q < ops; q++) {
    int op;
    cin >> op;
    int i = 0, j, k;
    ll v, w;
    bool undef = false;
    switch (op) {
      case 0: case 3: cin >> i >> v; V[i] = md(v); break;
      case 1: {
        ull u;
        cin >> i >> u;
        V[i] = (ll)(u % (ull)M);
        break;
      }
      case 2: cin >> i >> v >> w; V[i] = md((i128)v * w); break;
      case 4: cin >> i >> j >> k; V[i] = (V[j] + V[k]) % M; break;
      case 5: cin >> i >> j >> k; V[i] = md((i128)V[j] - V[k]); break;
      case 6: cin >> i >> j >> k; V[i] = mul(V[j], V[k]); break;
      case 7:
        cin >> i >> j >> k;
        if (invertible(V[k])) V[i] = mul(V[j], inv(V[k]));
        else undef = true;
        break;
      case 8: cin >> i >> j; V[i] = (V[i] + V[j]) % M; break;
      case 9: cin >> i >> j; V[i] = md((i128)V[i] - V[j]); break;
      case 10: cin >> i >> j; V[i] = mul(V[i], V[j]); break;
      case 11:
        cin >> i >> j;
        if (invertible(V[j])) V[i] = mul(V[i], inv(V[j]));
        else undef = true;
        break;
      case 12: cin >> i >> j; V[i] = md(-(i128)V[j]); break;
      case 13: cin >> i >> j; V[i] = V[j]; break;
      case 14:
        cin >> i >> j >> v;
        if (v >= 0) {
          V[i] = pw(V[j], (ull)v);
        } else if (invertible(V[j])) {
          ull e = (ull)(-(i128)v);
          V[i] = pw(inv(V[j]), e);
        } else {
          undef = true;
        }
        break;
      case 15:
        cin >> i >> j;
        if (invertible(V[j])) V[i] = inv(V[j]);
        else undef = true;
        break;
      case 16: {
        cin >> j >> k >> v;
        bool e1 = V[j] == V[k], e2 = V[j] == md(v);
        cout << e1 << !e1 << e2 << !e2 << e2 << !e2 << "\n";
        continue;
      }
      case 17: cin >> i >> j >> v; V[i] = md((i128)v - V[j]); break;
      case 18: cin >> i >> j >> v; V[i] = mul(V[j], md(v)); break;
      case 19:
        cin >> i >> j >> v;
        if (invertible(V[j])) V[i] = mul(md(v), inv(V[j]));
        else undef = true;
        break;
      case 20:
        cin >> i >> j >> v;
        V[i] = md(((i128)V[j] - md(v)) * md(v));
        break;
      case 21: cin >> i >> v; V[i] = md(v); break;
    }
    if (undef) cout << "undef\n";
    else cout << V[i] << " " << V[i] << "\n";
  }

  int n, Q;
  cin >> n >> Q;
  vector<ll> A(n), B(n);
  for (int i = 0; i < n; i++) {
    ll a;
    cin >> a;
    A[i] = B[i] = md(a);
  }
  for (int q = 0; q < Q; q++) {
    int t;
    cin >> t;
    int l, r, p;
    ll b, c;
    switch (t) {
      case 0:
        cin >> l >> r >> b >> c;
        for (int x = l; x < r; x++) A[x] = md((i128)md(b) * A[x] + md(c));
        break;
      case 1: {
        cin >> l >> r;
        ll s = 0;
        for (int x = l; x < r; x++) s = (s + A[x]) % M;
        cout << s << " " << (r - l) % M << "\n";
        break;
      }
      case 2: cin >> p >> b; A[p] = md(b); break;
      case 3: cin >> p; cout << A[p] << " " << A[p] << "\n"; break;
      case 4: cin >> p >> b >> c; A[p] = md((i128)md(b) * A[p] + md(c)); break;
      case 5:
        cin >> l >> r >> b;
        for (int x = l; x < r; x++) B[x] = mul(B[x], md(b));
        break;
      case 6: {
        cin >> l >> r;
        ll s = 0;
        for (int x = l; x < r; x++) s = (s + B[x]) % M;
        cout << s << "\n";
        break;
      }
      case 7: cin >> p >> b; B[p] = md(b); break;
      case 8: {
        ll sa = 0, sb = 0;
        for (int x = 0; x < n; x++) sa = (sa + A[x]) % M, sb = (sb + B[x]) % M;
        cout << sa << " " << n % M << " " << sb << "\n";
        break;
      }
      case 9: cin >> p; cout << B[p] << "\n"; break;
    }
  }
}
