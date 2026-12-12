// オイラーの定理を使わない愚直解
// m <= 3000: x^0, x^1, ... mod m を並べて周期を見つける。指数の実際の値が 10^4 以下ならその回数だけ掛け、
//            大きければ指数を (見つけた周期) で割った余りを再帰で求めて列を引く
// m > 3000:  3 段目から上の実際の値を V として、(...((a1^a2)^a2)...)^a2 と V 回べき乗する
#include <bits/stdc++.h>
#include <cassert>
using namespace std;
typedef long long ll;
const ll CAP = 10001;

vector<ll> a, real_;   // real_[i]: i 段目から上の塔の実際の値 (CAP で打ち切る)

ll periodic(int i, ll m) {
    if (i == (int)a.size()) return 1 % m;
    ll x = a[i] % m;
    if (real_[i + 1] < CAP) {
        ll r = 1 % m;
        for (ll j = 0; j < real_[i + 1]; j++) r = r * x % m;
        return r;
    }
    vector<ll> seq, pos(m, -1);
    ll cur = 1 % m;
    while (pos[cur] < 0) {
        pos[cur] = seq.size();
        seq.push_back(cur);
        cur = cur * x % m;
    }
    ll start = pos[cur], len = (ll)seq.size() - start;
    ll idx = len == 1 ? 0 : periodic(i + 1, len);   // 指数 mod len
    while (idx < start) idx += len;
    return seq[idx];
}

ll repeated(ll m) {
    int n = a.size();
    if (n == 0) return 1 % m;
    if (n == 1) return a[0] % m;
    assert(real_[2] < CAP);
    ll x = a[0] % m;
    for (ll t = 0; t < real_[2]; t++) {
        ll r = 1 % m, y = x;
        for (ll e = a[1]; e; e /= 2) {
            if (e % 2) r = (__int128)r * y % m;
            y = (__int128)y * y % m;
        }
        x = r;
    }
    return x;
}

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int type;
        ll m;
        scanf("%d", &type);
        if (type == 0) {
            ll x, b;
            scanf("%lld %lld %lld", &x, &b, &m);
            if (b > 1000) b = 1000 + b % 2;   // 高さの偶奇は残す
            a.assign(b, x);
        } else {
            int n;
            scanf("%d %lld", &n, &m);
            a.assign(n, 0);
            for (auto& x : a) scanf("%lld", &x);
        }
        int n = a.size();
        real_.assign(n + 1, 1);
        for (int i = n - 1; i >= 0; i--) {
            ll r = 1;
            for (ll j = 0; j < real_[i + 1]; j++) {
                ll nxt = min<__int128>(CAP, (__int128)r * a[i]);
                if (nxt == r || nxt == 0) { r = nxt; break; }   // もう変わらない
                r = nxt;
            }
            real_[i] = r;
        }
        printf("%lld\n", m <= 3000 ? periodic(0, m) : repeated(m));
    }
}
