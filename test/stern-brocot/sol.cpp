#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);
#include "../../Math/stern-brocot.hpp"

using SB = SternBrocot;
using Frac = SB::Frac;
typedef __int128 lll;

void out(Frac f) { printf(" %lld/%lld", f.first, f.second); }
void out(pair<Frac, Frac> f) { out(f.first), out(f.second); }
bool le(Frac a, Frac b) { return (lll)a.first * b.second <= (lll)b.first * a.second; }

ll depth(const SB::Path& path) {
    ll s = 0;
    for (auto [c, k] : path) s += k;
    return s;
}

// 隣り合う回が別の向きで、回数が正
bool normalized(const SB::Path& path) {
    rep(i, (int)path.size()) {
        if (path[i].second < 1) return false;
        if (i && path[i].first == path[i - 1].first) return false;
    }
    return true;
}

// 判定に渡る値と回数を確かめながら search を呼ぶ
template <class F>
pair<Frac, Frac> checked_search(ll n, F ok) {
    int calls = 0;
    auto res = SB::search(n, [&](ll p, ll q) {
        calls++;
        if (p < 1 || q < 1 || p > n || q > n || gcd(p, q) != 1) puts("BAD argument");
        return ok(p, q);
    });
    if (calls > 3 * log2(n) + 3) puts("BAD number of calls");
    return res;
}

// 大きい値。正しさを性質で確かめる
void large(Frac a, Frac b, ll k, ll n) {
    auto path = SB::encode(a);
    if (!normalized(path) || SB::decode(path) != a) puts("BAD encode");

    auto [lo, hi] = SB::range(a);
    if (lo.first + hi.first != a.first || lo.second + hi.second != a.second) puts("BAD range");
    if ((lll)hi.first * lo.second - (lll)lo.first * hi.second != 1) puts("BAD range det");

    // a, b の間にあって、a, b をどちらも部分木に含む
    Frac m = SB::lca(a, b);
    auto [l, r] = SB::range(m);
    for (Frac f : {a, b}) if (le(f, l) || le(r, f)) puts("BAD lca range");
    if (!(le(a, m) && le(m, b)) && !(le(b, m) && le(m, a))) puts("BAD lca");
    if (SB::lca(b, a) != m || SB::lca(a, a) != a) puts("BAD lca symmetry");

    ll d = depth(path);
    if (SB::ancestor(a, d) != a || SB::ancestor(a, d + 1) != Frac(-1, -1)) puts("BAD ancestor depth");
    Frac c = SB::ancestor(a, k);
    if (k > d) {
        if (c != Frac(-1, -1)) puts("BAD ancestor none");
    } else if (depth(SB::encode(c)) != k || SB::lca(a, c) != c) puts("BAD ancestor");

    // x 以下・x 以上で、隣り合っていて、間の分数はどれも n を超える
    auto res = SB::approximate(n, a.first, a.second);
    auto [p, q] = res;
    if (a.first <= n && a.second <= n) {
        if (p != a || q != a) puts("BAD approximate exact");
    } else {
        if (max(p.first, p.second) > n || max(q.first, q.second) > n) puts("BAD approximate n");
        if (!le(p, a) || !le(a, q)) puts("BAD approximate order");
        if ((lll)q.first * p.second - (lll)p.first * q.second != 1) puts("BAD approximate det");
        if (p.first + q.first <= n && p.second + q.second <= n) puts("BAD approximate gap");
        if (checked_search(n, [&](ll s, ll t) { return le({s, t}, a); }) != res) puts("BAD search");
    }
    puts("ok");
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int t;
        scanf("%d", &t);
        if (t == 1) {
            ll a, b, c, d, k;
            scanf("%lld %lld %lld %lld %lld", &a, &b, &c, &d, &k);
            auto path = SB::encode({a, b});
            printf("%d", (int)path.size());
            for (auto [ch, n] : path) printf(" %c %lld", ch, n);
            out(SB::decode(path));
            out(SB::lca({a, b}, {c, d}));
            out(SB::ancestor({a, b}, k));
            out(SB::range({a, b}));
            puts("");
            if (SB::encode({a * 6, b * 6}) != path) puts("BAD encode reduce");
        } else if (t == 2) {
            int m;
            scanf("%d", &m);
            SB::Path path(m);
            for (auto& [c, n] : path) scanf(" %c %lld", &c, &n);
            Frac f = SB::decode(path);
            out(f);
            puts("");
            if (SB::encode(f) != path) puts("BAD encode");
        } else if (t == 3) {
            ll n, x, y;
            scanf("%lld %lld %lld", &n, &x, &y);
            out(SB::approximate(n, x, y));
            puts("");
        } else if (t == 4) {
            ll n, x, y;
            int type;
            scanf("%lld %lld %lld %d", &n, &x, &y, &type);
            out(checked_search(n, [&](ll p, ll q) {
                if (type == 0) return (lll)p * y <= (lll)x * q;
                if (type == 1) return (lll)p * y < (lll)x * q;
                if (type == 2) return (lll)p * p * y <= (lll)x * q * q;
                return type == 3;
            }));
            puts("");
        } else {
            ll a, b, c, d, k, n;
            scanf("%lld %lld %lld %lld %lld %lld", &a, &b, &c, &d, &k, &n);
            large({a, b}, {c, d}, k, n);
        }
    }
}
