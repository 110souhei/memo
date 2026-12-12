// 愚直解: 触った添字の値だけを map で持ち、区間の集約は左から順に結合する
// max_right は、n が小さければ定義どおり r を 1 つずつ増やす。大きければ map の添字だけを順に見る (ほかは単位元なので条件が変わらない)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;
const ll MOD = 998244353;

struct Func {
    ll a = 1, b = 0, w = 0;
};
Func mul(const Func& f, const Func& g) {   // f のあとに g
    return Func{f.a * g.a % MOD, (f.b * g.a + g.b) % MOD, f.w + g.w};
}
string mul(const string& s, const string& t) { return s + t; }
bool ok(const Func& f, ll x) { return f.w <= x; }
bool ok(const string& s, const string& x) { return s.size() <= x.size() && x.substr(0, s.size()) == s; }
void in(ll& x) { cin >> x; }
void in(Func& f) { cin >> f.a >> f.b >> f.w; }
void in(string& s) {
    cin >> s;
    if (s == ".") s = "";
}
void out(const Func& f) { cout << f.a << " " << f.b << " " << f.w << "\n"; }
void out(const string& s) { cout << '"' << s << "\"\n"; }

template <typename S, typename X>
void solve(ll n, int q) {
    map<ll, S> a;
    auto get = [&](ll k) { return a.count(k) ? a[k] : S(); };
    auto prod = [&](ll l, ll r) {
        S res = S();
        for (auto& [k, v] : a) {
            if (l <= k && k < r) res = mul(res, v);
        }
        return res;
    };
    while (q--) {
        int c;
        cin >> c;
        if (c <= 1) {
            ll k;
            S v;
            cin >> k;
            in(v);
            a[k] = c == 0 ? v : mul(get(k), v);
        } else if (c == 2) {
            ll k;
            cin >> k;
            out(get(k));
        } else if (c == 3) {
            ll l, r;
            cin >> l >> r;
            out(prod(l, r));
        } else {
            ll l, r;
            X x;
            cin >> l;
            in(x);
            if (n <= 100) {
                for (r = l; r < n && ok(prod(l, r + 1), x);) r++;
            } else {
                r = n;
                for (auto& [k, v] : a) {
                    if (k >= l && !ok(prod(l, k + 1), x)) {
                        r = k;
                        break;
                    }
                }
            }
            cout << r << "\n";
        }
    }
    out(prod(0, n));
}

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, q;
        ll n;
        cin >> type >> n >> q;
        if (type == 0) solve<Func, ll>(n, q);
        else solve<string, string>(n, q);
    }
}
