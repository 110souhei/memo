#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../String/run-enumerate.hpp"

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n;
        cin >> n;
        string s;
        if (n > 0) cin >> s;
        auto runs = run_enumerate(s);
        // vector でも同じ結果になる
        vector<int> a(n);
        vector<ll> b(n);
        rep(i, n) a[i] = s[i] - 'b', b[i] = (s[i] - 'b') * INF / 2;
        if (run_enumerate(a) != runs) puts("BAD vector<int>");
        if (run_enumerate(b) != runs) puts("BAD vector<ll>");
        // 連から数えた tandem repeat (開始位置と長さの組) の個数
        ll tandem = 0;
        for (auto [p, l, r] : runs) {
            for (int len = 2 * p; len <= r - l; len += 2 * p) tandem += r - l - len + 1;
        }
        printf("%d %lld\n", (int)runs.size(), tandem);
        for (auto [p, l, r] : runs) printf("%d %d %d\n", p, l, r);
    }
}
