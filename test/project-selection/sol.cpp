#include <bits/stdc++.h>
#include <cassert>
#define rep(i,n) for(int i=0; i< (n); i++)
using namespace std;
typedef long long ll;
typedef pair<int,int> P;
const int mod = 998244353;
const int inf = (1<<30);
const ll INF = (1ull<<62);

#include "../../Graph/project-selection.hpp"

// 出力: 各ケースの最小値 (制約を満たせなければ INF)
// 返った割り当てで項を計算し直し、制約を満たし最小値と一致するかを確かめる。だめなら BAD を出す
int main() {
    int T;
    cin >> T;
    while (T--) {
        int N, M;
        cin >> N >> M;
        ProjectSelection ps(N);
        vector<vector<ll>> terms(M);
        rep(q, M) {
            int ty;
            cin >> ty;
            int len = vector<int>{1, 3, 6, 2, 2, 11, 3}[ty];
            terms[q].resize(len + 1);
            terms[q][0] = ty;
            rep(k, len) cin >> terms[q][k + 1];
            auto& t = terms[q];
            if (ty == 0) ps.add_const(t[1]);
            if (ty == 1) ps.add_1(t[1], t[2], t[3]);
            if (ty == 2) ps.add_2(t[1], t[2], t[3], t[4], t[5], t[6]);
            if (ty == 3) ps.add_imply(t[1], t[2]);
            if (ty == 4) ps.fix(t[1], t[2]);
            if (ty == 5) {
                array<ll, 8> f;
                rep(s, 8) f[s] = t[4 + s];
                ps.add_3(t[1], t[2], t[3], f);
            }
            if (ty == 6) ps.add_01(t[1], t[2], t[3]);
        }
        auto [val, x] = ps.solve();
        auto again = ps.solve();
        if (again.first != val || again.second != x) puts("BAD twice");
        if (val == numeric_limits<ll>::max()) {
            if (!x.empty()) puts("BAD infeasible x");
            puts("INF");
            continue;
        }
        if ((int)x.size() != N) {
            puts("BAD size");
            continue;
        }
        ll c = 0;
        bool ok = true;
        for (auto& t : terms) {
            int ty = t[0];
            if (ty == 0) c += t[1];
            if (ty == 1) c += x[t[1]] ? t[3] : t[2];
            if (ty == 2) c += t[3 + 2 * x[t[1]] + x[t[2]]];
            if (ty == 3 && x[t[1]] && !x[t[2]]) ok = false;
            if (ty == 4 && x[t[1]] != t[2]) ok = false;
            if (ty == 5) c += t[4 + 4 * x[t[1]] + 2 * x[t[2]] + x[t[3]]];
            if (ty == 6 && !x[t[1]] && x[t[2]]) c += t[3];
        }
        if (!ok) puts("BAD constraint");
        if (c != val) puts("BAD value");
        printf("%lld\n", val);
    }
}
