// k 回の移動は、周期に入るまでを 1 歩ずつ進め、残りは周期の長さで割って求める。max_step は 1 歩ずつ (n 歩で動かなくなる)
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, mono;
        ll max_k;
        cin >> n >> max_k >> mono;
        vector<int> nxt(n);
        vector<ll> w(n);
        for (auto& x : nxt) cin >> x;
        for (auto& x : w) cin >> x;
        int q;
        cin >> q;
        while (q--) {
            char c;
            int v;
            cin >> c >> v;
            if (c == 'j') {
                ll k;
                cin >> k;
                vector<ll> first(n, -1), pre;   // pre[i]: i 歩目までの重みの和
                vector<int> at;
                int u = v;
                ll s = 0;
                for (ll i = 0;; i++) {
                    if (i == k) break;
                    if (first[u] >= 0) {
                        ll st = first[u], len = i - st, cyc = s - pre[st];
                        ll rest = k - i, full = rest / len, r = rest % len;
                        s += full * cyc + (pre[st + r] - pre[st]);
                        u = at[st + r];
                        break;
                    }
                    first[u] = i, pre.push_back(s), at.push_back(u);
                    s += w[u], u = nxt[u];
                }
                printf("%d %lld\n", u, s);
            } else {
                int x;
                cin >> x;
                ll k = 0;
                int u = v;
                while (k < max_k && k <= n + 1 && nxt[u] <= x) u = nxt[u], k++;
                if (k > n) k = max_k;   // 動かなくなったまま x 以下
                printf("%lld\n", k);
            }
        }
    }
}
