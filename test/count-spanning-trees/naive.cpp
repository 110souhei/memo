// 愚直解: n - 1 本の辺の組を全部選び、DFS で全頂点がつながるものを数える
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    scanf("%d", &T);
    while (T--) {
        int n, m;
        scanf("%d %d", &n, &m);
        vector<int> eu(m), ev(m);
        for (int i = 0; i < m; i++) scanf("%d %d", &eu[i], &ev[i]);
        long long cnt = 0;
        for (int mask = 0; mask < (1 << m); mask++) {
            if (__builtin_popcount(mask) != n - 1) continue;
            vector<vector<int>> adj(n);
            for (int i = 0; i < m; i++)
                if (mask >> i & 1) adj[eu[i]].push_back(ev[i]), adj[ev[i]].push_back(eu[i]);
            vector<int> seen(n, 0), st = {0};
            seen[0] = 1;
            int reached = 1;
            while (!st.empty()) {
                int v = st.back();
                st.pop_back();
                for (int w : adj[v])
                    if (!seen[w]) seen[w] = 1, reached++, st.push_back(w);
            }
            if (reached == n) cnt++;
        }
        printf("%lld\n", cnt % 998244353);
    }
}
