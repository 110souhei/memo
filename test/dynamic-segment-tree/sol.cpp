#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/dynamic-segment-tree.hpp"

struct A {
    ll a, b, w;
};
void read(A& x) { cin >> x.a >> x.b >> x.w; }
void read(string& s) {
    cin >> s;
    if (s == ".") s = "";
}
void print(const A& x) { printf("%lld %lld %lld\n", x.a, x.b, x.w); }
void print(const string& s) { printf("\"%s\"\n", s.c_str()); }

// check(x) は、入力から読んだ x に対する max_right の条件を返す
template <typename X, typename S, typename Op, typename Check>
void solve(ll n, int q, Op op, S e, Check check) {
    DynamicSegmentTree seg(n, op, e);
    set<ll> touched;
    while (q--) {
        int c;
        cin >> c;
        if (c <= 1) {
            ll k;
            S x;
            cin >> k;
            read(x);
            if (c == 0) seg.set(k, x);
            else seg.apply(k, x);
            touched.insert(k);
            if (seg.d.size() != touched.size() + 1) puts("BAD node count");
        } else if (c == 2) {
            ll k;
            cin >> k;
            print(seg.get(k));
        } else if (c == 3) {
            ll l, r;
            cin >> l >> r;
            print(seg.prod(l, r));
        } else {
            ll l;
            X x;
            cin >> l;
            if constexpr (is_same_v<X, string>) read(x);
            else cin >> x;
            printf("%lld\n", seg.max_right(l, check(x)));
        }
    }
    print(seg.all_prod());
    // 深さは (n を半分にしていって 1 になるまでの回数) + 1 以下
    auto depth = [&](auto self, int t) -> int { return t == 0 ? 0 : 1 + max(self(self, seg.d[t].l), self(self, seg.d[t].r)); };
    int lim = 1;
    for (ll x = n; x > 1; x -= x / 2) lim++;
    if (depth(depth, seg.root) > lim) puts("BAD depth");
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, q;
        ll n;
        cin >> type >> n >> q;
        if (type == 0) {
            auto op = [](const A& f, const A& g) { return A{g.a * f.a % mod, (g.a * f.b + g.b) % mod, f.w + g.w}; };
            solve<ll>(n, q, op, A{1, 0, 0}, [](ll x) { return [x](const A& s) { return s.w <= x; }; });
        } else {
            auto op = [](const string& s, const string& t) { return s + t; };
            solve<string>(n, q, op, string(), [](const string& x) { return [x](const string& s) { return x.starts_with(s); }; });
        }
    }
}
