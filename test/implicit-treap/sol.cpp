#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/implicit-treap.hpp"

// 2 本を同じ操作で動かす。出力: s は「和 ハッシュ」、v は列全体
// 1 本目: 値 = {和, 個数}、作用 = x -> b x + c (mod 998244353)
// 2 本目: 値 = {多項式ハッシュ, 基数の冪} (結合が可換でないので、反転で逆順の集約が要る)。作用した区間は set で書き直す
const ll B = 1000003, MD = 998244353;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, q;
        cin >> n >> q;
        vector<ll> init(n);
        for (auto& x : init) cin >> x;
        // 1 本目: 和と個数、アフィン作用
        auto f1 = [](P a, P b) { return P((a.first + b.first) % MD, a.second + b.second); };
        auto g1 = [](P a, pair<ll, ll> e) { return P((e.first * a.first + e.second * a.second) % MD, a.second); };
        auto h1 = [](pair<ll, ll> a, pair<ll, ll> b) { return make_pair(a.first * b.first % MD, (a.second * b.first + b.second) % MD); };
        vector<P> v1;
        for (ll x : init) v1.push_back(P(x, 1));
        ImplicitTreap t1(v1, f1, g1, h1, P(0, 0), make_pair(1LL, 0LL));
        // 2 本目: 多項式ハッシュ (可換でない)、作用なし。値は 1 本目と同じに保つ (作用した区間は set で書き直す)
        auto f2 = [](pair<ll, ll> a, pair<ll, ll> b) { return make_pair((a.first * b.second + b.first) % MD, a.second * b.second % MD); };
        auto g2 = [](pair<ll, ll> a, int) { return a; };
        auto h2 = [](int, int) { return 0; };
        vector<pair<ll, ll>> v2;
        for (ll x : init) v2.push_back({x, B});
        ImplicitTreap t2(v2, f2, g2, h2, make_pair(0LL, 1LL), 0);
        while (q--) {
            char c;
            cin >> c;
            if (c == 'i') {
                int p, x;
                cin >> p >> x;
                t1.insert(p, P(x, 1)), t2.insert(p, {x, B});
            } else if (c == 'e') {
                int p;
                cin >> p;
                t1.erase(p), t2.erase(p);
            } else if (c == 'r') {
                int l, r;
                cin >> l >> r;
                t1.reverse(l, r), t2.reverse(l, r);
            } else if (c == 'a') {
                int l, r, b, cc;
                cin >> l >> r >> b >> cc;
                t1.apply(l, r, make_pair((ll)b, (ll)cc));
                for (int i = l; i < r; i++) t2.set(i, {t1.get(i).first, B});
            } else if (c == 's') {
                int l, r;
                cin >> l >> r;
                printf("%d %lld\n", t1.prod(l, r).first, t2.prod(l, r).first);
            } else if (c == 't') {
                int p, x;
                cin >> p >> x;
                t1.set(p, P(x, 1)), t2.set(p, {x, B});
            } else {
                auto a = t1.to_vector();
                printf("%d:", t1.size());
                for (auto& x : a) printf(" %d", x.first);
                printf("\n");
            }
        }
    }
}
