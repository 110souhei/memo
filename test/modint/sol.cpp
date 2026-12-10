// modint.hpp を使って gen.cpp の入力を処理する。naive.cpp と出力を比べる。
// 前半: 変数 V[0..3] への演算列。後半: lazy-segtree.cpp に modint を乗せた区間アフィン変換・区間和など。
// 逆元がない割り算 (法と互いに素でない数で割る) は "undef" を出して何もしない。
#include <bits/stdc++.h>
#include <cassert>  // GCC 16 の bits/stdc++.h は <cassert> を含まない
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;  // template/t.cpp と同じグローバル変数 (名前の衝突がないことも確かめる)
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Math/modint.hpp"
#include "../../DataStructure/lazy-segment-tree.hpp"

// constexpr で使えること
static_assert(mint::get_mod() == 998244353);
static_assert(mint(-1).val() == 998244352);
static_assert(mint(2).inv() * 2 == 1);
static_assert(mint(3).pow(-2) * 9 == 1);
static_assert(-mint(0) == 0 && -mint(1) == -1);
static_assert(ModInt<1000000007>(1000000007LL * 3 + 5) == 5);

template <int M>
void run() {
  using Z = ModInt<M>;
  auto invertible = [](const Z &a) { return std::gcd((ll)a.val(), (ll)M) == 1; };
  cout << Z::get_mod() << "\n";

  const int K = 4;
  vector<Z> V(K);
  int ops;
  cin >> ops;
  rep(_, ops) {
    int op;
    cin >> op;
    int i = 0, j, k;
    ll v, w;
    bool undef = false;
    switch (op) {
      case 0: cin >> i >> v; V[i] = v; break;
      case 1: {
        unsigned long long u;
        cin >> i >> u;
        V[i] = Z(u);
        break;
      }
      case 2: cin >> i >> v >> w; V[i] = Z((__int128)v * w); break;
      case 3:
        cin >> i;
        cin >> V[i];  // operator>> を確かめる
        break;
      case 4: cin >> i >> j >> k; V[i] = V[j] + V[k]; break;
      case 5: cin >> i >> j >> k; V[i] = V[j] - V[k]; break;
      case 6: cin >> i >> j >> k; V[i] = V[j] * V[k]; break;
      case 7:
        cin >> i >> j >> k;
        if (invertible(V[k])) V[i] = V[j] / V[k];
        else undef = true;
        break;
      case 8: cin >> i >> j; V[i] += V[j]; break;
      case 9: cin >> i >> j; V[i] -= V[j]; break;
      case 10: cin >> i >> j; V[i] *= V[j]; break;
      case 11:
        cin >> i >> j;
        if (invertible(V[j])) V[i] /= V[j];
        else undef = true;
        break;
      case 12: cin >> i >> j; V[i] = -V[j]; break;
      case 13: cin >> i >> j; V[i] = +V[j]; break;
      case 14:
        cin >> i >> j >> v;
        if (v >= 0 || invertible(V[j])) V[i] = V[j].pow(v);
        else undef = true;
        break;
      case 15:
        cin >> i >> j;
        if (invertible(V[j])) V[i] = V[j].inv();
        else undef = true;
        break;
      case 16:
        cin >> j >> k >> v;
        cout << (V[j] == V[k]) << (V[j] != V[k]) << (V[j] == v) << (V[j] != v)
             << (v == V[j]) << (v != V[j]) << "\n";
        continue;
      case 17: cin >> i >> j >> v; V[i] = v - V[j]; break;
      case 18: cin >> i >> j >> v; V[i] = V[j] * v; break;
      case 19:
        cin >> i >> j >> v;
        if (invertible(V[j])) V[i] = v / V[j];
        else undef = true;
        break;
      case 20:
        cin >> i >> j >> v;
        V[i] = V[j];
        V[i] -= v;
        V[i] *= v;
        break;
      case 21: {
        int x;
        cin >> i >> x;
        V[i] = x;
        break;
      }
    }
    if (undef) cout << "undef\n";
    else cout << V[i] << " " << V[i].val() << "\n";
  }

  // 遅延セグ木: A は (和, 長さ) に x -> b x + c を作用, B は区間積を作用 (作用素が Z そのもの)
  int n, Q;
  cin >> n >> Q;
  using S = pair<Z, Z>;
  using E = pair<Z, Z>;
  vector<S> initA(n);
  vector<Z> initB(n);
  rep(i, n) {
    ll a;
    cin >> a;
    initA[i] = S(a, 1);
    initB[i] = a;
  }
  auto fa = [](const S &a, const S &b) { return S(a.first + b.first, a.second + b.second); };
  auto ga = [](const S &a, const E &e) {
    return S(e.first * a.first + e.second * a.second, a.second);
  };
  auto ha = [](const E &p, const E &q) {
    return E(q.first * p.first, q.first * p.second + q.second);
  };
  auto segA = get_lazy_segment_tree(initA, fa, ga, ha, S(0, 0), E(1, 0));
  auto fb = [](const Z &a, const Z &b) { return a + b; };
  auto gb = [](const Z &a, const Z &e) { return a * e; };
  auto hb = [](const Z &p, const Z &q) { return p * q; };
  auto segB = get_lazy_segment_tree(initB, fb, gb, hb, Z(0), Z(1));

  rep(_, Q) {
    int t;
    cin >> t;
    int l, r, p;
    ll b, c;
    switch (t) {
      case 0: cin >> l >> r >> b >> c; segA.apply(l, r, E(b, c)); break;
      case 1: {
        cin >> l >> r;
        S s = segA.prod(l, r);
        cout << s.first << " " << s.second << "\n";
        break;
      }
      case 2: cin >> p >> b; segA.set(p, S(b, 1)); break;
      case 3: cin >> p; cout << segA.get(p).first << " " << segA[p].first << "\n"; break;
      case 4: cin >> p >> b >> c; segA.apply(p, E(b, c)); break;
      case 5: cin >> l >> r >> b; segB.apply(l, r, Z(b)); break;
      case 6: cin >> l >> r; cout << segB.prod(l, r) << "\n"; break;
      case 7: cin >> p >> b; segB.set(p, b); break;
      case 8: {
        S s = segA.all_prod();
        cout << s.first << " " << s.second << " " << segB.all_prod() << "\n";
        break;
      }
      case 9: cin >> p; cout << segB.get(p) << "\n"; break;
    }
  }
}

int main() {
  ll M;
  cin >> M;
  if (M == 1) run<1>();
  else if (M == 2) run<2>();
  else if (M == 3) run<3>();
  else if (M == 4) run<4>();
  else if (M == 6) run<6>();
  else if (M == 7) run<7>();
  else if (M == 1000000) run<1000000>();
  else if (M == 998244353) run<998244353>();
  else if (M == 1000000007) run<1000000007>();
  else if (M == 2147483646) run<2147483646>();
  else if (M == 2147483647) run<2147483647>();
  else cout << "unknown mod\n";
}
