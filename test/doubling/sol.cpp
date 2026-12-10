#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Misc/doubling.hpp"

// 出力: j は「行き先 重みの和」、m は最大の回数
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
        Doubling d(nxt, max_k, w), d0(nxt, max_k);
        int q;
        cin >> q;
        while (q--) {
            char c;
            int v;
            cin >> c >> v;
            if (c == 'j') {
                ll k;
                cin >> k;
                auto [u, s] = d.jump_sum(v, k);
                if (u != d0.jump(v, k)) puts("BAD jump");
                printf("%d %lld\n", u, s);
            } else {
                int x;
                cin >> x;
                printf("%lld\n", d0.max_step(v, [&](int u) { return u <= x; }));
            }
        }
    }
}
