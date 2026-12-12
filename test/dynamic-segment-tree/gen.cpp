// 使い方: gen <seed>
// 出力: T / 各ケース「type n q」とクエリ q 行。はじめはすべて単位元。どちらのモノイドも可換でない
// type 0: 値は「a b w」(一次関数 x -> a x + b (mod 998244353) と、重み w >= 0 の和)
// type 1: 値は文字列 (結合は連結)。空文字列は「.」と書く
//   「0 k v」a[k] を v にする、「1 k v」a[k] のうしろに v を結合する、「2 k」a[k]、「3 l r」[l, r) の集約
//   「4 l x」max_right。条件は type 0 では「重みの和 <= x」、type 1 では「文字列 x の接頭辞である」
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main(int argc, char** argv) {
    mt19937_64 rng(atoll(argv[1]));
    const ll MOD = 998244353;
    int T = 40;
    printf("%d\n", T);
    for (int tc = 0; tc < T; tc++) {
        int type = tc % 2, q = 150;
        ll n;
        int t = rng() % 10;
        if (t == 0) n = rng() % 3;
        else if (t <= 3) n = 1 + rng() % 40;
        else if (t <= 5) n = (1LL << (rng() % 59)) + (ll)(rng() % 3) - 1;
        else if (t <= 7) n = 1000000000000000000LL;
        else n = 1 + rng() % 1000000000000000000LL;
        printf("%d %lld %d\n", type, n, q);

        // 触る添字の候補。散らばったもの、かたまったもの (端や真ん中の近く)、小さい順・大きい順
        vector<ll> pos;
        int kind = rng() % 5, m = 1 + rng() % (rng() % 2 ? 8 : 100);
        ll base = rng() % 4 == 0 ? 0 : rng() % 3 == 0 ? n - 1 : rng() % 2 ? n / 2 : (n ? rng() % n : 0);
        for (int i = 0; i < m && n > 0; i++) {
            ll p = kind == 0 ? (ll)(rng() % n) : kind == 1 ? base + (ll)(rng() % 60) - 30 : kind == 2 ? i : kind == 3 ? n - 1 - i : base + i;
            pos.push_back(clamp(p, 0LL, n - 1));
        }
        auto border = [&]() -> ll {   // 区間の端 (0 以上 n 以下)
            if (n == 0 || rng() % 6 == 0) return rng() % 2 ? 0 : n;
            if (rng() % 6 == 0) return rng() % (n + 1);
            return clamp(pos[rng() % pos.size()] + (ll)(rng() % 3) - 1, 0LL, n);
        };
        bool small = rng() % 3 == 0;   // 同じ値ばかりのケース
        map<ll, string> s;             // type 1 の今の列 (答えが自明にならない x を作るため)
        map<ll, ll> w;                 // type 0 の今の重み
        int done = 0;
        for (int i = 0; i < q; i++) {
            int c = n == 0 ? 3 + rng() % 2 : rng() % 5;
            if (c <= 1) {
                ll k = done < (int)pos.size() && rng() % 2 ? pos[done++] : pos[rng() % pos.size()];
                if (type == 0) {
                    ll a = small ? rng() % 2 + 1 : rng() % MOD, b = small ? 1 : rng() % MOD, x = small ? rng() % 2 : rng() % 1000000000;
                    if (rng() % 8 == 0) a = 1, b = 0, x = 0;
                    printf("%d %lld %lld %lld %lld\n", c, k, a, b, x);
                    w[k] = c == 0 ? x : w[k] + x;
                } else {
                    string x;
                    int len = rng() % 4;
                    for (int j = 0; j < len; j++) x += small ? 'a' : "ab"[rng() % 2];
                    printf("%d %lld %s\n", c, k, x.empty() ? "." : x.c_str());
                    s[k] = c == 0 ? x : s[k] + x;
                }
            } else if (c == 2) {
                printf("2 %lld\n", rng() % 4 ? pos[rng() % pos.size()] : (ll)(rng() % n));
            } else if (c == 3) {
                ll l = border(), r = border();
                if (l > r) swap(l, r);
                printf("3 %lld %lld\n", l, r);
            } else {
                ll l = border();
                if (type == 0) {
                    ll sum = 0;
                    for (auto it = w.lower_bound(l); it != w.end(); ++it) sum += it->second;
                    ll x = rng() % 8 == 0 ? sum : rng() % (sum + 1);
                    printf("4 %lld %lld\n", l, x);
                } else {
                    string x;
                    for (auto it = s.lower_bound(l); it != s.end(); ++it) x += it->second;
                    if (rng() % 4) x.resize(rng() % (x.size() + 1));
                    if (!x.empty() && rng() % 4 == 0) x[rng() % x.size()] ^= 'a' ^ 'b';
                    printf("4 %lld %s\n", l, x.empty() ? "." : x.c_str());
                }
            }
        }
    }
}
