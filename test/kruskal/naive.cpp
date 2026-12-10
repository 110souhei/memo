// 辺の部分集合を全部試す。森であるもののうち辺の本数が最大 (= 全域森) で、コストが最小のもの
#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int n, m;
        cin >> n >> m;
        vector<array<int, 3>> es(m);
        for (auto& e : es) cin >> e[0] >> e[1] >> e[2];
        int bestCnt = -1;
        ll bestCost = 0;
        for (int S = 0; S < (1 << m); S++) {
            vector<int> par(n);
            iota(par.begin(), par.end(), 0);
            function<int(int)> f = [&](int x) { return par[x] == x ? x : par[x] = f(par[x]); };
            bool ok = true;
            int cnt = 0;
            ll c = 0;
            for (int i = 0; i < m && ok; i++) {
                if (!(S >> i & 1)) continue;
                int a = f(es[i][0]), b = f(es[i][1]);
                if (a == b) ok = false;
                else par[a] = b, cnt++, c += es[i][2];
            }
            if (!ok) continue;
            if (cnt > bestCnt || (cnt == bestCnt && c < bestCost)) bestCnt = cnt, bestCost = c;
        }
        printf("%lld %d\n", bestCost, bestCnt);
    }
}
