// 愚直解: 各頂点を K 回まで取り出すダイクストラ。i 回目に取り出した長さが i 番目に短い歩道
#include <bits/stdc++.h>
using namespace std;

int main() {
    int T;
    cin >> T;
    while (T--) {
        int type, N, M, s, t, K;
        cin >> type >> N >> M >> s >> t >> K;
        vector<vector<pair<int, long long>>> g(N);
        for (int i = 0; i < M; i++) {
            int u, v;
            long long c;
            cin >> u >> v >> c;
            g[u].push_back({v, c});
            if (type) g[v].push_back({u, c});
        }
        vector<int> cnt(N);
        vector<long long> res;
        set<tuple<long long, long long, int>> q;   // {長さ, 通し番号, 頂点}
        long long id = 0;
        q.insert({0, id++, s});
        while (!q.empty()) {
            auto [d, i, v] = *q.begin();
            q.erase(q.begin());
            if (cnt[v] == K) continue;
            cnt[v]++;
            if (v == t) res.push_back(d);
            for (auto [to, c] : g[v]) if (cnt[to] < K) q.insert({d + c, id++, to});
        }
        printf("%d", (int)res.size());
        for (auto x : res) printf(" %lld", x);
        puts("");
    }
}
