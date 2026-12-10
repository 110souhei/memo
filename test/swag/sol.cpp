#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../DataStructure/swag.hpp"

// 一次関数の合成 (可換でない)。先に入れたものを先に適用する: f(a, b) = b ∘ a
int main() {
    int T;
    cin >> T;
    while (T--) {
        int q;
        cin >> q;
        using L = pair<ll, ll>;
        auto comp = [](L a, L b) { return L(a.first * b.first % mod, (a.second * b.first + b.second) % mod); };
        SWAG sw(comp, L(1, 0));
        while (q--) {
            char c;
            cin >> c;
            if (c == 'p') {
                ll a, b;
                cin >> a >> b;
                sw.push(L(a, b));
            } else if (c == 'o') {
                sw.pop();
            } else if (c == 'f') {
                ll x;
                cin >> x;
                auto [a, b] = sw.fold();
                printf("%lld\n", (a * x + b) % mod);
            } else {
                if (sw.empty()) printf("empty\n");
                else printf("%lld %lld %d\n", sw.front().first, sw.front().second, sw.size());
            }
        }
    }
}
